#include "database.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <sqlite3.h>
#include <zstd.h>

namespace database
{
    struct db
    {
        sqlite3* handle = nullptr;
        sqlite3_stmt* stmt_lookup = nullptr;
        sqlite3_stmt* stmt_insert = nullptr;
        sqlite3_stmt* stmt_insert_orig = nullptr;
        sqlite3_stmt* stmt_delete_orig = nullptr;
        sqlite3_stmt* stmt_pull = nullptr;
        sqlite3_stmt* stmt_list_sets = nullptr;
        sqlite3_stmt* stmt_charts_for_set = nullptr;
        sqlite3_stmt* stmt_exists = nullptr;
        sqlite3_stmt* stmt_count = nullptr;
    };

    namespace
    {
        constexpr char kCreate[] =
            "CREATE TABLE IF NOT EXISTS settings ("
            "  key TEXT PRIMARY KEY NOT NULL,"
            "  value NOT NULL"
            ");"
            "CREATE TABLE IF NOT EXISTS chart_set ("
            "  id   INTEGER PRIMARY KEY,"
            "  name TEXT NOT NULL UNIQUE"
            ");"
            "CREATE TABLE IF NOT EXISTS original_charts ("
            "  music_id   INTEGER NOT NULL,"
            "  difficulty INTEGER NOT NULL,"
            "  hash       TEXT    NOT NULL,"
            "  PRIMARY KEY (music_id, difficulty)"
            ");"
            "CREATE TABLE IF NOT EXISTS charts ("
            "  chart_set     INTEGER NOT NULL REFERENCES chart_set(id),"
            "  music_id      INTEGER NOT NULL,"
            "  difficulty    INTEGER NOT NULL,"
            "  hash          TEXT    NOT NULL,"
            "  notes         INTEGER NOT NULL,"
            "  radar_notes   INTEGER, radar_peak INTEGER, radar_scratch INTEGER,"
            "  radar_soflan  INTEGER, radar_charge INTEGER, radar_chord INTEGER,"
            "  data          BLOB    NOT NULL,"
            "  PRIMARY KEY (chart_set, music_id, difficulty),"
            "  FOREIGN KEY (music_id, difficulty)"
            "    REFERENCES original_charts(music_id, difficulty)"
            "    ON DELETE CASCADE"
            ");"
            "CREATE TABLE IF NOT EXISTS local_players ("
            "  iidx_id    TEXT    PRIMARY KEY NOT NULL,"
            "  dj_name    TEXT    NOT NULL DEFAULT '',"
            "  pid        INTEGER NOT NULL DEFAULT 0,"
            "  sgrade     INTEGER NOT NULL DEFAULT -1,"
            "  dgrade     INTEGER NOT NULL DEFAULT -1,"
            "  qpro_head  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_hair  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_face  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_hand  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_body  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_back  INTEGER NOT NULL DEFAULT 0,"
            "  qpro_valid INTEGER NOT NULL DEFAULT 0,"
            "  updated_at INTEGER NOT NULL DEFAULT 0"
            ");"
            "CREATE TABLE IF NOT EXISTS local_scores ("
            "  iidx_id     TEXT    NOT NULL,"
            "  chart_hash  TEXT    NOT NULL DEFAULT '',"
            "  chart_set   INTEGER NOT NULL DEFAULT -1,"
            "  play_style  INTEGER NOT NULL DEFAULT 1,"
            "  is_battle   INTEGER NOT NULL DEFAULT 0,"
            "  music_id    INTEGER NOT NULL,"
            "  diff        INTEGER NOT NULL,"
            "  ex_score    INTEGER NOT NULL DEFAULT 0,"
            "  clear_flg   INTEGER NOT NULL DEFAULT 0,"
            "  miss_num    INTEGER NOT NULL DEFAULT -1,"
            "  option1     INTEGER NOT NULL DEFAULT 0,"
            "  option2     INTEGER NOT NULL DEFAULT 0,"
            "  ghost       BLOB,"
            "  ghost_gauge BLOB,"
            "  qpro_head   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_hair   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_face   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_hand   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_body   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_back   INTEGER NOT NULL DEFAULT 0,"
            "  qpro_valid  INTEGER NOT NULL DEFAULT 0,"
            "  updated_at  INTEGER NOT NULL DEFAULT 0,"
            "  PRIMARY KEY (iidx_id, chart_hash, play_style, is_battle, music_id, diff)"
            ");"
            "CREATE INDEX IF NOT EXISTS idx_local_scores_chart"
            "  ON local_scores (chart_hash, play_style, is_battle, music_id, diff);"
            "CREATE INDEX IF NOT EXISTS idx_local_scores_set"
            "  ON local_scores (chart_set, play_style, is_battle, music_id, diff);";

        constexpr char kSeedChartSets[] =
            "INSERT OR IGNORE INTO chart_set (id, name)"
            " VALUES (0, 'Kiraku'), (1, 'Kichiku'), (2, 'All-Scratch'),"
            " (3, 'Kiraku (experimental v0.2)'), (4, 'Kichiku (experimental v0.2)'),"
            " (5, 'All-Scratch (experimental v0.2)');";

        constexpr char kPragma[] =
            "PRAGMA journal_mode=WAL;"
            "PRAGMA synchronous=NORMAL;"
            "PRAGMA foreign_keys=ON;";

        constexpr char kPragmaDelete[] =
            "PRAGMA journal_mode=DELETE;";

        constexpr char kLookup[] =
            "SELECT c.hash, c.notes,"
            "  c.radar_notes, c.radar_peak, c.radar_scratch,"
            "  c.radar_soflan, c.radar_charge, c.radar_chord, o.hash"
            " FROM charts c JOIN original_charts o"
            "   ON o.music_id = c.music_id AND o.difficulty = c.difficulty"
            " WHERE c.chart_set=?1 AND c.music_id=?2 AND c.difficulty=?3;";

        constexpr char kDeleteOrig[] =
            "DELETE FROM original_charts"
            " WHERE music_id=?1 AND difficulty=?2;";

        constexpr char kInsert[] =
            "INSERT OR REPLACE INTO charts"
            " (chart_set, music_id, difficulty, hash, notes,"
            "  radar_notes, radar_peak, radar_scratch, radar_soflan,"
            "  radar_charge, radar_chord, data)"
            " VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11, ?12);";

        constexpr char kInsertOrig[] =
            "INSERT OR IGNORE INTO original_charts (music_id, difficulty, hash)"
            " VALUES (?1, ?2, ?3);";

        constexpr char kPull[] =
            "SELECT hash, notes, data FROM charts"
            " WHERE chart_set=?1 AND music_id=?2 AND difficulty=?3;";

        constexpr char kListSets[] =
            "SELECT id, name FROM chart_set ORDER BY id;";

        constexpr char kChartsForSet[] =
            "SELECT music_id, difficulty, hash, notes,"
            "  radar_notes, radar_peak, radar_scratch,"
            "  radar_soflan, radar_charge, radar_chord"
            " FROM charts WHERE chart_set=?1 ORDER BY music_id, difficulty;";

        constexpr char kExists[] =
            "SELECT 1 FROM charts WHERE hash=?1 LIMIT 1;";

        constexpr char kCount[] =
            "SELECT COUNT(*) FROM charts;";

        constexpr char kLoadSettings[] =
            "SELECT key, value FROM settings;";

        constexpr char kSaveSettings[] =
            "INSERT INTO settings (key, value) VALUES (?1, ?2)"
            " ON CONFLICT(key) DO UPDATE SET value=excluded.value;";

        auto bind_key(sqlite3_stmt* stmt, int chart_set, int music_id,
                      int difficulty) -> void
        {
            sqlite3_bind_int(stmt, 1, chart_set);
            sqlite3_bind_int(stmt, 2, music_id);
            sqlite3_bind_int(stmt, 3, difficulty);
        }

        auto bind_music_key(sqlite3_stmt* stmt, int music_id, int difficulty)
            -> void
        {
            sqlite3_bind_int(stmt, 1, music_id);
            sqlite3_bind_int(stmt, 2, difficulty);
        }

        auto read_radar(sqlite3_stmt* stmt, int base_col, int out[6]) -> void
        {
            for (int i = 0; i < 6; ++i)
                out[i] = sqlite3_column_int(stmt, base_col + i);
        }

        auto bind_radar(sqlite3_stmt* stmt, int base_param, const int radar[6])
            -> void
        {
            for (int i = 0; i < 6; ++i)
                sqlite3_bind_int(stmt, base_param + i, radar[i]);
        }

        auto read_row(sqlite3_stmt* stmt) -> std::optional<chart_row>
        {
            if (sqlite3_step(stmt) != SQLITE_ROW)
                return std::nullopt;

            chart_row row;
            row.hash  = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            row.notes = sqlite3_column_int(stmt, 1);
            read_radar(stmt, 2, row.radar);
            return row;
        }

        constexpr int ZSTD_LEVEL = 3;

        auto compress_blob(const std::vector<std::uint8_t>& data)
            -> std::vector<std::uint8_t>
        {
            if (data.empty())
                return {};

            auto const bound = ZSTD_compressBound(data.size());
            auto out = std::vector<std::uint8_t>(bound);
            auto const n = ZSTD_compress(
                out.data(), bound, data.data(), data.size(), ZSTD_LEVEL);
            if (ZSTD_isError(n))
                return {};

            out.resize(n);
            return out;
        }

        auto decompress_into(const std::uint8_t* src, std::size_t src_size,
                             std::uint8_t* dst, std::size_t capacity)
            -> std::size_t
        {
            if (src == nullptr || src_size == 0 || dst == nullptr)
                return 0;

            auto const content = ZSTD_getFrameContentSize(src, src_size);
            if (content == ZSTD_CONTENTSIZE_ERROR ||
                content == ZSTD_CONTENTSIZE_UNKNOWN ||
                content > capacity)
                return 0;

            auto const n = ZSTD_decompress(dst, capacity, src, src_size);
            return ZSTD_isError(n) ? 0 : n;
        }
        
        auto write_settings(sqlite3* handle, const settings_t& values) -> bool
        {
            sqlite3_stmt* stmt = nullptr;
            auto result = sqlite3_prepare_v2(handle, kSaveSettings, -1, &stmt, nullptr);
            if (result != SQLITE_OK)
                return false;

            for (auto const& [key, value] : values)
            {
                result = sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_TRANSIENT);
                if (result != SQLITE_OK)
                    break;

                if (auto const* integer = std::get_if<std::int64_t>(&value))
                    result = sqlite3_bind_int64(stmt, 2, *integer);
                else if (auto const* number = std::get_if<double>(&value))
                    result = sqlite3_bind_double(stmt, 2, *number);
                else
                {
                    auto const& text = std::get<std::string>(value);
                    result = sqlite3_bind_text(stmt, 2, text.data(),
                                               static_cast<int>(text.size()), SQLITE_TRANSIENT);
                }

                if (result != SQLITE_OK)
                    break;

                result = sqlite3_step(stmt);
                if (result != SQLITE_DONE)
                    break;

                result = sqlite3_reset(stmt);
                if (result != SQLITE_OK)
                    break;
            }
            sqlite3_finalize(stmt);
            return result == SQLITE_OK;
        }
    }

    auto open(const char* path) -> db*
    {
        auto* d = new db;
        if (sqlite3_open(path, &d->handle) != SQLITE_OK)
        {
            delete d;
            return nullptr;
        }
        sqlite3_exec(d->handle, kPragma, nullptr, nullptr, nullptr);

        if (sqlite3_exec(d->handle, kCreate, nullptr, nullptr, nullptr) != SQLITE_OK)
        {
            sqlite3_close(d->handle);
            delete d;
            return nullptr;
        }
        sqlite3_exec(d->handle, kSeedChartSets, nullptr, nullptr, nullptr);

        sqlite3_prepare_v2(d->handle, kLookup, -1, &d->stmt_lookup, nullptr);        sqlite3_prepare_v2(d->handle, kInsert,  -1, &d->stmt_insert, nullptr);
        sqlite3_prepare_v2(d->handle, kInsertOrig, -1, &d->stmt_insert_orig, nullptr);
        sqlite3_prepare_v2(d->handle, kDeleteOrig, -1, &d->stmt_delete_orig, nullptr);
        sqlite3_prepare_v2(d->handle, kPull, -1, &d->stmt_pull, nullptr);
        sqlite3_prepare_v2(d->handle, kListSets, -1, &d->stmt_list_sets, nullptr);
        sqlite3_prepare_v2(d->handle, kChartsForSet, -1, &d->stmt_charts_for_set, nullptr);
        sqlite3_prepare_v2(d->handle, kExists, -1, &d->stmt_exists, nullptr);
        sqlite3_prepare_v2(d->handle, kCount, -1, &d->stmt_count, nullptr);
        return d;
    }

    void close(db* d)
    {
        if (!d) return;
        sqlite3_finalize(d->stmt_lookup);
        sqlite3_finalize(d->stmt_insert);
        sqlite3_finalize(d->stmt_insert_orig);
        sqlite3_finalize(d->stmt_delete_orig);
        sqlite3_finalize(d->stmt_pull);
        sqlite3_finalize(d->stmt_list_sets);
        sqlite3_finalize(d->stmt_charts_for_set);
        sqlite3_finalize(d->stmt_exists);
        sqlite3_finalize(d->stmt_count);
        sqlite3_close(d->handle);
        delete d;
    }

    auto lookup(db* d, int chart_set, int music_id, int difficulty,
                const std::string& orig_hash) -> std::optional<chart_row>
    {
        if (!d) return std::nullopt;

        auto* stmt = d->stmt_lookup;
        sqlite3_reset(stmt);
        bind_key(stmt, chart_set, music_id, difficulty);

        auto row = read_row(stmt);
        if (!row)
        {
            sqlite3_reset(stmt);
            return std::nullopt;
        }

        auto const stored = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 8));
        if (stored != orig_hash)
        {
            sqlite3_reset(stmt);
            auto* del = d->stmt_delete_orig;
            sqlite3_reset(del);
            bind_music_key(del, music_id, difficulty);
            sqlite3_step(del);
            sqlite3_reset(del);
            return std::nullopt;
        }

        row->chart_set   = chart_set;
        row->music_id    = music_id;
        row->difficulty  = difficulty;
        sqlite3_reset(stmt);
        return row;
    }

    void insert(db* d, const chart_row& row, const std::string& orig_hash)
    {
        if (!d) return;

        auto* orig = d->stmt_insert_orig;
        sqlite3_reset(orig);
        bind_music_key(orig, row.music_id, row.difficulty);
        sqlite3_bind_text(orig, 3, orig_hash.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(orig);

        auto* stmt = d->stmt_insert;
        sqlite3_reset(stmt);
        bind_key(stmt, row.chart_set, row.music_id, row.difficulty);
        sqlite3_bind_text(stmt, 4, row.hash.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 5, static_cast<int>(row.notes));
        bind_radar(stmt, 6, row.radar);

        auto const compressed = compress_blob(row.data);
        auto const* blob = compressed.empty()
            ? reinterpret_cast<const std::uint8_t*>("")
            : compressed.data();
        sqlite3_bind_blob(stmt, 12, blob,
            static_cast<int>(compressed.size()), SQLITE_TRANSIENT);
        sqlite3_step(stmt);
    }

    auto pull(db* d, int chart_set, int music_id, int difficulty,
              std::uint8_t* dst, std::size_t capacity)
        -> std::optional<pulled_chart>
    {
        if (!d || dst == nullptr)
            return std::nullopt;

        auto* stmt = d->stmt_pull;
        sqlite3_reset(stmt);
        bind_key(stmt, chart_set, music_id, difficulty);

        if (sqlite3_step(stmt) != SQLITE_ROW)
        {
            sqlite3_reset(stmt);
            return std::nullopt;
        }

        auto const* blob = static_cast<const std::uint8_t*>(
            sqlite3_column_blob(stmt, 2));
        auto const size = sqlite3_column_bytes(stmt, 2);
        if (blob == nullptr || size == 0)
        {
            sqlite3_reset(stmt);
            return std::nullopt;
        }

        auto const written = decompress_into(blob, static_cast<std::size_t>(size),
            dst, capacity);
        if (written == 0)
        {
            sqlite3_reset(stmt);
            return std::nullopt;
        }

        auto result = pulled_chart {
            .hash = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)),
            .notes = static_cast<std::uint32_t>(sqlite3_column_int(stmt, 1)),
        };
        sqlite3_reset(stmt);
        return result;
    }

    auto list_sets(db* d) -> std::vector<std::pair<int, std::string>>
    {
        auto result = std::vector<std::pair<int, std::string>> {};
        if (!d) return result;

        auto* stmt = d->stmt_list_sets;
        sqlite3_reset(stmt);

        while (sqlite3_step(stmt) == SQLITE_ROW)
            result.emplace_back(sqlite3_column_int(stmt, 0),
                reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));

        sqlite3_reset(stmt);
        return result;
    }

    auto charts_for_set(db* d, int chart_set) -> std::vector<chart_row>
    {
        auto result = std::vector<chart_row> {};
        if (!d) return result;

        auto* stmt = d->stmt_charts_for_set;
        sqlite3_reset(stmt);
        sqlite3_bind_int(stmt, 1, chart_set);

        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            chart_row row;
            row.music_id   = sqlite3_column_int(stmt, 0);
            row.difficulty = sqlite3_column_int(stmt, 1);
            row.hash       = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            row.notes      = sqlite3_column_int(stmt, 3);
            read_radar(stmt, 4, row.radar);
            result.push_back(std::move(row));
        }

        sqlite3_reset(stmt);
        return result;
    }

    auto exists(db* d, const std::string& hash) -> bool
    {
        if (!d) return false;

        auto* stmt = d->stmt_exists;
        sqlite3_reset(stmt);
        sqlite3_bind_text(stmt, 1, hash.c_str(), -1, SQLITE_TRANSIENT);
        auto const found = sqlite3_step(stmt) == SQLITE_ROW;
        sqlite3_reset(stmt);
        return found;
    }

    auto chart_count(db* d) -> std::size_t
    {
        if (!d) return 0;

        auto* stmt = d->stmt_count;
        sqlite3_reset(stmt);
        if (sqlite3_step(stmt) != SQLITE_ROW)
        {
            sqlite3_reset(stmt);
            return 0;
        }
        auto const count = static_cast<std::size_t>(sqlite3_column_int64(stmt, 0));
        sqlite3_reset(stmt);
        return count;
    }

    void flush(db* d)
    {
        if (!d) return;

        sqlite3_reset(d->stmt_lookup);
        sqlite3_reset(d->stmt_insert);
        sqlite3_reset(d->stmt_insert_orig);
        sqlite3_reset(d->stmt_delete_orig);
        sqlite3_reset(d->stmt_pull);
        sqlite3_reset(d->stmt_list_sets);
        sqlite3_reset(d->stmt_charts_for_set);
        sqlite3_reset(d->stmt_exists);
        sqlite3_reset(d->stmt_count);

        sqlite3_wal_checkpoint_v2(
            d->handle, nullptr, SQLITE_CHECKPOINT_TRUNCATE, nullptr, nullptr);
        sqlite3_exec(d->handle, kPragmaDelete, nullptr, nullptr, nullptr);
    }

    auto load_settings(db* d) -> settings_t
    {
        if (!d)
            return {};

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kLoadSettings, -1, &stmt, nullptr) != SQLITE_OK)
            return {};

        settings_t settings;
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            auto const* key = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            switch (sqlite3_column_type(stmt, 1))
            {
                case SQLITE_INTEGER:
                {
                    auto const value = static_cast<std::int64_t>(sqlite3_column_int64(stmt, 1));
                    settings.emplace_back(key, value);
                    break;
                }
                case SQLITE_FLOAT:
                {
                    auto const value = sqlite3_column_double(stmt, 1);
                    settings.emplace_back(key, value);
                    break;
                }
                case SQLITE_TEXT:
                {
                    auto const* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                    settings.emplace_back(key, std::string(text, sqlite3_column_bytes(stmt, 1)));
                    break;
                }
            }
        }

        sqlite3_finalize(stmt);
        return settings;
    }

    auto save_settings(db* d, const settings_t& settings) -> bool
    {
        if (!d)
            return false;

        // Acquire the db mutex
        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);
        if (sqlite3_exec(d->handle, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr) != SQLITE_OK)
        {
            sqlite3_mutex_leave(mutex);
            return false;
        }

        // Write the settings to the database
        auto success = write_settings(d->handle, settings);

        // Commit, or roll back on failure
        if (success)
            success = sqlite3_exec(d->handle, "COMMIT;", nullptr, nullptr, nullptr) == SQLITE_OK;
        if (!success)
            sqlite3_exec(d->handle, "ROLLBACK;", nullptr, nullptr, nullptr);

        sqlite3_mutex_leave(mutex);
        return success;
    }

    namespace
    {
        auto current_unix_ms() -> std::int64_t
        {
            using namespace std::chrono;
            return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
        }

        auto read_text_col(sqlite3_stmt* stmt, int col) -> std::string
        {
            auto const* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, col));
            auto const bytes = sqlite3_column_bytes(stmt, col);
            if (text == nullptr || bytes <= 0)
                return {};
            return std::string(text, static_cast<std::size_t>(bytes));
        }

        auto read_blob_col(sqlite3_stmt* stmt, int col) -> std::vector<std::uint8_t>
        {
            auto const* data = static_cast<const std::uint8_t*>(sqlite3_column_blob(stmt, col));
            auto const bytes = sqlite3_column_bytes(stmt, col);
            if (data == nullptr || bytes <= 0)
                return {};
            return std::vector<std::uint8_t>(data, data + bytes);
        }
    }

    auto upsert_local_player(db* d, const local_player_row& player) -> bool
    {
        if (!d || player.iidx_id.empty())
            return false;

        constexpr char kSql[] =
            "INSERT INTO local_players"
            " (iidx_id, dj_name, pid, sgrade, dgrade,"
            "  qpro_head, qpro_hair, qpro_face, qpro_hand, qpro_body, qpro_back, qpro_valid, updated_at)"
            " VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11, ?12, ?13)"
            " ON CONFLICT(iidx_id) DO UPDATE SET"
            "   dj_name    = CASE WHEN excluded.dj_name != '' THEN excluded.dj_name ELSE local_players.dj_name END,"
            "   pid        = CASE WHEN excluded.pid != 0 THEN excluded.pid ELSE local_players.pid END,"
            "   sgrade     = CASE WHEN excluded.sgrade >= 0 THEN excluded.sgrade ELSE local_players.sgrade END,"
            "   dgrade     = CASE WHEN excluded.dgrade >= 0 THEN excluded.dgrade ELSE local_players.dgrade END,"
            "   qpro_head  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_head ELSE local_players.qpro_head END,"
            "   qpro_hair  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_hair ELSE local_players.qpro_hair END,"
            "   qpro_face  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_face ELSE local_players.qpro_face END,"
            "   qpro_hand  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_hand ELSE local_players.qpro_hand END,"
            "   qpro_body  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_body ELSE local_players.qpro_body END,"
            "   qpro_back  = CASE WHEN excluded.qpro_valid != 0 THEN excluded.qpro_back ELSE local_players.qpro_back END,"
            "   qpro_valid = CASE WHEN excluded.qpro_valid != 0 THEN 1 ELSE local_players.qpro_valid END,"
            "   updated_at = excluded.updated_at;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        sqlite3_stmt* stmt = nullptr;
        bool ok = false;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, player.iidx_id.data(), static_cast<int>(player.iidx_id.size()), SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, player.dj_name.data(), static_cast<int>(player.dj_name.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 3, player.pid);
            sqlite3_bind_int(stmt, 4, player.sgrade);
            sqlite3_bind_int(stmt, 5, player.dgrade);
            for (int i = 0; i < 6; ++i)
                sqlite3_bind_int(stmt, 6 + i, player.qpro[i]);
            sqlite3_bind_int(stmt, 12, player.has_qpro ? 1 : 0);
            sqlite3_bind_int64(stmt, 13, current_unix_ms());
            ok = (sqlite3_step(stmt) == SQLITE_DONE);
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return ok;
    }

    auto upsert_local_score(db* d, const local_score_row& row) -> bool
    {
        if (!d || row.iidx_id.empty() || row.music_id < 0 || row.diff < 0 || row.diff >= 5)
            return false;

        constexpr char kSelect[] =
            "SELECT ex_score, clear_flg, miss_num, option1, option2, LENGTH(ghost), qpro_valid"
            " FROM local_scores"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?3 AND is_battle=?4 AND music_id=?5 AND diff=?6;";

        constexpr char kInsertScore[] =
            "INSERT INTO local_scores"
            " (iidx_id, chart_hash, chart_set, play_style, is_battle, music_id, diff,"
            "  ex_score, clear_flg, miss_num, option1, option2, ghost, ghost_gauge,"
            "  qpro_head, qpro_hair, qpro_face, qpro_hand, qpro_body, qpro_back, qpro_valid, updated_at)"
            " VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11, ?12, ?13, ?14, ?15, ?16, ?17, ?18, ?19, ?20, ?21, ?22);";

        constexpr char kUpdateWithGhost[] =
            "UPDATE local_scores"
            " SET chart_set=?3, ex_score=?8, clear_flg=?9, miss_num=?10,"
            "     option1=?11, option2=?12, ghost=?13, ghost_gauge=?14,"
            "     qpro_head=?15, qpro_hair=?16, qpro_face=?17, qpro_hand=?18, qpro_body=?19, qpro_back=?20, qpro_valid=?21,"
            "     updated_at=?22"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?4 AND is_battle=?5 AND music_id=?6 AND diff=?7;";

        constexpr char kUpdateStatsOnly[] =
            "UPDATE local_scores"
            " SET chart_set=?3, clear_flg=?8, miss_num=?9, updated_at=?10"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?4 AND is_battle=?5 AND music_id=?6 AND diff=?7;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        if (sqlite3_exec(d->handle, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr) != SQLITE_OK)
        {
            sqlite3_mutex_leave(mutex);
            return false;
        }

        auto const now = row.updated_at > 0 ? row.updated_at : current_unix_ms();
        bool exists = false;
        int old_ex = 0;
        int old_clear = 0;
        int old_miss = -1;
        int old_ghost_len = 0;
        int old_qpro_valid = 0;

        sqlite3_stmt* sel = nullptr;
        bool ok = (sqlite3_prepare_v2(d->handle, kSelect, -1, &sel, nullptr) == SQLITE_OK);
        if (ok)
        {
            sqlite3_bind_text(sel, 1, row.iidx_id.data(), static_cast<int>(row.iidx_id.size()), SQLITE_TRANSIENT);
            sqlite3_bind_text(sel, 2, row.chart_hash.data(), static_cast<int>(row.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(sel, 3, row.play_style);
            sqlite3_bind_int(sel, 4, row.is_battle);
            sqlite3_bind_int(sel, 5, row.music_id);
            sqlite3_bind_int(sel, 6, row.diff);
            if (sqlite3_step(sel) == SQLITE_ROW)
            {
                exists = true;
                old_ex = sqlite3_column_int(sel, 0);
                old_clear = sqlite3_column_int(sel, 1);
                old_miss = sqlite3_column_int(sel, 2);
                old_ghost_len = sqlite3_column_int(sel, 5);
                old_qpro_valid = sqlite3_column_int(sel, 6);
            }
            sqlite3_finalize(sel);
        }

        if (ok)
        {
            auto const best_ex = exists ? std::max(old_ex, row.ex_score) : row.ex_score;
            auto const best_clear = exists ? std::max(old_clear, row.clear_flg) : row.clear_flg;
            int best_miss = row.miss_num;
            if (exists)
            {
                if (row.miss_num < 0)
                    best_miss = old_miss;
                else
                    best_miss = (old_miss < 0) ? row.miss_num : std::min(old_miss, row.miss_num);
            }

            auto const write_ghost = !exists ||
                (row.ex_score > old_ex) ||
                (row.ex_score >= old_ex && old_ghost_len == 0 && !row.ghost.empty()) ||
                (row.ex_score >= old_ex && old_qpro_valid == 0 && row.has_qpro);

            sqlite3_stmt* stmt = nullptr;
            if (!exists || write_ghost)
            {
                ok = (sqlite3_prepare_v2(d->handle, exists ? kUpdateWithGhost : kInsertScore, -1, &stmt, nullptr) == SQLITE_OK);
                if (ok)
                {
                    sqlite3_bind_text(stmt, 1, row.iidx_id.data(), static_cast<int>(row.iidx_id.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_text(stmt, 2, row.chart_hash.data(), static_cast<int>(row.chart_hash.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_int(stmt, 3, row.chart_set);
                    sqlite3_bind_int(stmt, 4, row.play_style);
                    sqlite3_bind_int(stmt, 5, row.is_battle);
                    sqlite3_bind_int(stmt, 6, row.music_id);
                    sqlite3_bind_int(stmt, 7, row.diff);
                    sqlite3_bind_int(stmt, 8, best_ex);
                    sqlite3_bind_int(stmt, 9, best_clear);
                    sqlite3_bind_int(stmt, 10, best_miss);
                    sqlite3_bind_int64(stmt, 11, static_cast<sqlite3_int64>(row.option1));
                    sqlite3_bind_int64(stmt, 12, static_cast<sqlite3_int64>(row.option2));
                    if (!row.ghost.empty())
                        sqlite3_bind_blob(stmt, 13, row.ghost.data(), static_cast<int>(row.ghost.size()), SQLITE_TRANSIENT);
                    else
                        sqlite3_bind_null(stmt, 13);
                    if (!row.ghost_gauge.empty())
                        sqlite3_bind_blob(stmt, 14, row.ghost_gauge.data(), static_cast<int>(row.ghost_gauge.size()), SQLITE_TRANSIENT);
                    else
                        sqlite3_bind_null(stmt, 14);
                    for (int i = 0; i < 6; ++i)
                        sqlite3_bind_int(stmt, 15 + i, row.qpro[i]);
                    sqlite3_bind_int(stmt, 21, row.has_qpro ? 1 : 0);
                    sqlite3_bind_int64(stmt, 22, now);
                    ok = (sqlite3_step(stmt) == SQLITE_DONE);
                    sqlite3_finalize(stmt);
                }
            }
            else
            {
                ok = (sqlite3_prepare_v2(d->handle, kUpdateStatsOnly, -1, &stmt, nullptr) == SQLITE_OK);
                if (ok)
                {
                    sqlite3_bind_text(stmt, 1, row.iidx_id.data(), static_cast<int>(row.iidx_id.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_text(stmt, 2, row.chart_hash.data(), static_cast<int>(row.chart_hash.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_int(stmt, 3, row.chart_set);
                    sqlite3_bind_int(stmt, 4, row.play_style);
                    sqlite3_bind_int(stmt, 5, row.is_battle);
                    sqlite3_bind_int(stmt, 6, row.music_id);
                    sqlite3_bind_int(stmt, 7, row.diff);
                    sqlite3_bind_int(stmt, 8, best_clear);
                    sqlite3_bind_int(stmt, 9, best_miss);
                    sqlite3_bind_int64(stmt, 10, now);
                    ok = (sqlite3_step(stmt) == SQLITE_DONE);
                    sqlite3_finalize(stmt);
                }
            }
        }

        if (ok)
            ok = (sqlite3_exec(d->handle, "COMMIT;", nullptr, nullptr, nullptr) == SQLITE_OK);
        if (!ok)
            sqlite3_exec(d->handle, "ROLLBACK;", nullptr, nullptr, nullptr);

        sqlite3_mutex_leave(mutex);
        return ok;
    }

    auto migrate_local_scores(
        db* d,
        const local_player_row& player,
        const local_score_scope& scope,
        const std::vector<local_score_row>& rows) -> std::size_t
    {
        if (!d || player.iidx_id.empty() || rows.empty())
            return 0;

        upsert_local_player(d, player);

        constexpr char kSelect[] =
            "SELECT ex_score, clear_flg, miss_num"
            " FROM local_scores"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?3 AND is_battle=?4 AND music_id=?5 AND diff=?6;";

        constexpr char kInsert[] =
            "INSERT INTO local_scores"
            " (iidx_id, chart_hash, chart_set, play_style, is_battle, music_id, diff,"
            "  ex_score, clear_flg, miss_num, option1, option2, ghost, ghost_gauge,"
            "  qpro_head, qpro_hair, qpro_face, qpro_hand, qpro_body, qpro_back, qpro_valid, updated_at)"
            " VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, 0, 0, NULL, NULL, ?11, ?12, ?13, ?14, ?15, ?16, ?17, ?18);";

        constexpr char kUpdateHigherEx[] =
            "UPDATE local_scores"
            " SET chart_set=?3, ex_score=?8, clear_flg=?9, miss_num=?10,"
            "     option1=0, option2=0, ghost=NULL, ghost_gauge=NULL,"
            "     qpro_head=?11, qpro_hair=?12, qpro_face=?13, qpro_hand=?14, qpro_body=?15, qpro_back=?16, qpro_valid=?17,"
            "     updated_at=?18"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?4 AND is_battle=?5 AND music_id=?6 AND diff=?7;";

        constexpr char kUpdateStatsOnly[] =
            "UPDATE local_scores"
            " SET chart_set=?3, clear_flg=?8, miss_num=?9, updated_at=?10"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?4 AND is_battle=?5 AND music_id=?6 AND diff=?7;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        if (sqlite3_exec(d->handle, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr) != SQLITE_OK)
        {
            sqlite3_mutex_leave(mutex);
            return 0;
        }

        sqlite3_stmt* sel = nullptr;
        sqlite3_stmt* ins = nullptr;
        sqlite3_stmt* upd_ex = nullptr;
        sqlite3_stmt* upd_stats = nullptr;

        bool ok =
            sqlite3_prepare_v2(d->handle, kSelect, -1, &sel, nullptr) == SQLITE_OK &&
            sqlite3_prepare_v2(d->handle, kInsert, -1, &ins, nullptr) == SQLITE_OK &&
            sqlite3_prepare_v2(d->handle, kUpdateHigherEx, -1, &upd_ex, nullptr) == SQLITE_OK &&
            sqlite3_prepare_v2(d->handle, kUpdateStatsOnly, -1, &upd_stats, nullptr) == SQLITE_OK;

        auto const now = current_unix_ms();
        std::size_t migrated = 0;

        if (ok)
        {
            for (auto const& row : rows)
            {
                if (row.music_id < 0 || row.diff < 0 || row.diff >= 5)
                    continue;
                if (row.ex_score <= 0 && row.clear_flg <= 0 && row.miss_num < 0)
                    continue;

                sqlite3_reset(sel);
                sqlite3_bind_text(sel, 1, player.iidx_id.data(), static_cast<int>(player.iidx_id.size()), SQLITE_TRANSIENT);
                sqlite3_bind_text(sel, 2, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
                sqlite3_bind_int(sel, 3, scope.play_style);
                sqlite3_bind_int(sel, 4, scope.is_battle);
                sqlite3_bind_int(sel, 5, row.music_id);
                sqlite3_bind_int(sel, 6, row.diff);

                bool exists = false;
                int old_ex = 0;
                int old_clear = 0;
                int old_miss = -1;
                if (sqlite3_step(sel) == SQLITE_ROW)
                {
                    exists = true;
                    old_ex = sqlite3_column_int(sel, 0);
                    old_clear = sqlite3_column_int(sel, 1);
                    old_miss = sqlite3_column_int(sel, 2);
                }

                auto const better_ex = !exists || (row.ex_score > old_ex);
                auto const better_clear = !exists || (row.clear_flg > old_clear);
                auto const better_miss = !exists || (row.miss_num >= 0 && (old_miss < 0 || row.miss_num < old_miss));

                if (exists && !better_ex && !better_clear && !better_miss)
                    continue;

                auto const best_ex = exists ? std::max(old_ex, row.ex_score) : row.ex_score;
                auto const best_clear = exists ? std::max(old_clear, row.clear_flg) : row.clear_flg;
                int best_miss = row.miss_num;
                if (exists)
                {
                    if (row.miss_num < 0)
                        best_miss = old_miss;
                    else
                        best_miss = (old_miss < 0) ? row.miss_num : std::min(old_miss, row.miss_num);
                }

                if (!exists || better_ex)
                {
                    auto* stmt = exists ? upd_ex : ins;
                    sqlite3_reset(stmt);
                    sqlite3_bind_text(stmt, 1, player.iidx_id.data(), static_cast<int>(player.iidx_id.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_text(stmt, 2, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_int(stmt, 3, scope.chart_set);
                    sqlite3_bind_int(stmt, 4, scope.play_style);
                    sqlite3_bind_int(stmt, 5, scope.is_battle);
                    sqlite3_bind_int(stmt, 6, row.music_id);
                    sqlite3_bind_int(stmt, 7, row.diff);
                    sqlite3_bind_int(stmt, 8, best_ex);
                    sqlite3_bind_int(stmt, 9, best_clear);
                    sqlite3_bind_int(stmt, 10, best_miss);
                    for (int i = 0; i < 6; ++i)
                        sqlite3_bind_int(stmt, 11 + i, player.qpro[i]);
                    sqlite3_bind_int(stmt, 17, player.has_qpro ? 1 : 0);
                    sqlite3_bind_int64(stmt, 18, now);
                    if (sqlite3_step(stmt) != SQLITE_DONE)
                    {
                        ok = false;
                        break;
                    }
                    ++migrated;
                }
                else
                {
                    sqlite3_reset(upd_stats);
                    sqlite3_bind_text(upd_stats, 1, player.iidx_id.data(), static_cast<int>(player.iidx_id.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_text(upd_stats, 2, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
                    sqlite3_bind_int(upd_stats, 3, scope.chart_set);
                    sqlite3_bind_int(upd_stats, 4, scope.play_style);
                    sqlite3_bind_int(upd_stats, 5, scope.is_battle);
                    sqlite3_bind_int(upd_stats, 6, row.music_id);
                    sqlite3_bind_int(upd_stats, 7, row.diff);
                    sqlite3_bind_int(upd_stats, 8, best_clear);
                    sqlite3_bind_int(upd_stats, 9, best_miss);
                    sqlite3_bind_int64(upd_stats, 10, now);
                    if (sqlite3_step(upd_stats) != SQLITE_DONE)
                    {
                        ok = false;
                        break;
                    }
                    ++migrated;
                }
            }
        }

        sqlite3_finalize(sel);
        sqlite3_finalize(ins);
        sqlite3_finalize(upd_ex);
        sqlite3_finalize(upd_stats);

        if (ok)
            ok = (sqlite3_exec(d->handle, "COMMIT;", nullptr, nullptr, nullptr) == SQLITE_OK);
        if (!ok)
        {
            sqlite3_exec(d->handle, "ROLLBACK;", nullptr, nullptr, nullptr);
            migrated = 0;
        }

        sqlite3_mutex_leave(mutex);
        return migrated;
    }

    auto load_local_scores_for_player(db* d, const std::string& iidx_id, const local_score_scope& scope) -> std::vector<local_score_row>
    {
        auto rows = std::vector<local_score_row> {};
        if (!d || iidx_id.empty())
            return rows;

        constexpr char kSql[] =
            "SELECT chart_hash, chart_set, music_id, diff, ex_score, clear_flg, miss_num, option1, option2, updated_at"
            " FROM local_scores"
            " WHERE iidx_id=?1 AND chart_hash=?2 AND play_style=?3 AND is_battle=?4;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, iidx_id.data(), static_cast<int>(iidx_id.size()), SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 3, scope.play_style);
            sqlite3_bind_int(stmt, 4, scope.is_battle);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                local_score_row r;
                r.iidx_id = iidx_id;
                r.chart_hash = read_text_col(stmt, 0);
                r.chart_set = sqlite3_column_int(stmt, 1);
                r.play_style = scope.play_style;
                r.is_battle = scope.is_battle;
                r.music_id = sqlite3_column_int(stmt, 2);
                r.diff = sqlite3_column_int(stmt, 3);
                r.ex_score = sqlite3_column_int(stmt, 4);
                r.clear_flg = sqlite3_column_int(stmt, 5);
                r.miss_num = sqlite3_column_int(stmt, 6);
                r.option1 = static_cast<std::uint64_t>(sqlite3_column_int64(stmt, 7));
                r.option2 = static_cast<std::uint64_t>(sqlite3_column_int64(stmt, 8));
                r.updated_at = sqlite3_column_int64(stmt, 9);
                rows.push_back(std::move(r));
            }
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return rows;
    }

    auto load_local_score_detail(db* d, const std::string& iidx_id, const local_score_scope& scope, int music_id, int diff) -> std::optional<local_score_row>
    {
        if (!d || iidx_id.empty() || music_id < 0 || diff < 0 || diff >= 5)
            return std::nullopt;

        constexpr char kSql[] =
            "SELECT s.chart_set, s.ex_score, s.clear_flg, s.miss_num, s.option1, s.option2, s.ghost, s.ghost_gauge,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_head ELSE COALESCE(p.qpro_head, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_hair ELSE COALESCE(p.qpro_hair, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_face ELSE COALESCE(p.qpro_face, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_hand ELSE COALESCE(p.qpro_hand, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_body ELSE COALESCE(p.qpro_body, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_back ELSE COALESCE(p.qpro_back, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 OR COALESCE(p.qpro_valid, 0) != 0 THEN 1 ELSE 0 END,"
            "  s.updated_at"
            " FROM local_scores s"
            " LEFT JOIN local_players p ON p.iidx_id = s.iidx_id"
            " WHERE s.iidx_id=?1 AND s.chart_hash=?2 AND s.play_style=?3 AND s.is_battle=?4 AND s.music_id=?5 AND s.diff=?6;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        std::optional<local_score_row> result;
        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, iidx_id.data(), static_cast<int>(iidx_id.size()), SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 3, scope.play_style);
            sqlite3_bind_int(stmt, 4, scope.is_battle);
            sqlite3_bind_int(stmt, 5, music_id);
            sqlite3_bind_int(stmt, 6, diff);
            if (sqlite3_step(stmt) == SQLITE_ROW)
            {
                local_score_row r;
                r.iidx_id = iidx_id;
                r.chart_hash = scope.chart_hash;
                r.chart_set = sqlite3_column_int(stmt, 0);
                r.play_style = scope.play_style;
                r.is_battle = scope.is_battle;
                r.music_id = music_id;
                r.diff = diff;
                r.ex_score = sqlite3_column_int(stmt, 1);
                r.clear_flg = sqlite3_column_int(stmt, 2);
                r.miss_num = sqlite3_column_int(stmt, 3);
                r.option1 = static_cast<std::uint64_t>(sqlite3_column_int64(stmt, 4));
                r.option2 = static_cast<std::uint64_t>(sqlite3_column_int64(stmt, 5));
                r.ghost = read_blob_col(stmt, 6);
                r.ghost_gauge = read_blob_col(stmt, 7);
                for (int i = 0; i < 6; ++i)
                    r.qpro[i] = sqlite3_column_int(stmt, 8 + i);
                r.has_qpro = (sqlite3_column_int(stmt, 14) != 0);
                r.updated_at = sqlite3_column_int64(stmt, 15);
                result = std::move(r);
            }
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return result;
    }

    auto load_local_store_tops(db* d, const local_score_scope& scope) -> std::vector<local_score_row>
    {
        auto rows = std::vector<local_score_row> {};
        if (!d)
            return rows;

        constexpr char kSql[] =
            "SELECT s.iidx_id, COALESCE(p.dj_name, ''), s.music_id, s.diff, s.ex_score, s.clear_flg"
            " FROM local_scores s"
            " LEFT JOIN local_players p ON p.iidx_id = s.iidx_id"
            " WHERE s.chart_hash=?1 AND s.play_style=?2 AND s.is_battle=?3 AND s.ex_score > 0"
            " ORDER BY s.music_id ASC, s.diff ASC, s.ex_score DESC, s.clear_flg DESC, s.updated_at ASC;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, scope.play_style);
            sqlite3_bind_int(stmt, 3, scope.is_battle);
            int last_mid = -1;
            int last_diff = -1;
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                auto const mid = sqlite3_column_int(stmt, 2);
                auto const diff = sqlite3_column_int(stmt, 3);
                if (mid == last_mid && diff == last_diff)
                    continue;
                last_mid = mid;
                last_diff = diff;

                local_score_row r;
                r.iidx_id = read_text_col(stmt, 0);
                r.dj_name = read_text_col(stmt, 1);
                r.chart_hash = scope.chart_hash;
                r.chart_set = scope.chart_set;
                r.play_style = scope.play_style;
                r.is_battle = scope.is_battle;
                r.music_id = mid;
                r.diff = diff;
                r.ex_score = sqlite3_column_int(stmt, 4);
                r.clear_flg = sqlite3_column_int(stmt, 5);
                rows.push_back(std::move(r));
            }
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return rows;
    }

    auto load_local_crates(db* d, const local_score_scope& scope) -> std::vector<local_crate_row>
    {
        auto rows = std::vector<local_crate_row> {};
        if (!d)
            return rows;

        constexpr char kSql[] =
            "SELECT music_id, diff,"
            "  COUNT(*),"
            "  SUM(CASE WHEN clear_flg > 1 THEN 1 ELSE 0 END),"
            "  SUM(CASE WHEN clear_flg > 4 THEN 1 ELSE 0 END),"
            "  SUM(CASE WHEN clear_flg > 5 THEN 1 ELSE 0 END),"
            "  SUM(CASE WHEN clear_flg > 6 THEN 1 ELSE 0 END)"
            " FROM local_scores"
            " WHERE chart_hash=?1 AND play_style=?2 AND is_battle=?3 AND clear_flg > 0"
            " GROUP BY music_id, diff;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, scope.play_style);
            sqlite3_bind_int(stmt, 3, scope.is_battle);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                auto const total = sqlite3_column_int(stmt, 2);
                if (total <= 0)
                    continue;

                local_crate_row r;
                r.music_id = sqlite3_column_int(stmt, 0);
                r.diff = sqlite3_column_int(stmt, 1);
                r.clear_rate = (sqlite3_column_int(stmt, 3) * 1000) / total;
                r.hard_rate = (sqlite3_column_int(stmt, 4) * 1000) / total;
                r.exh_rate = (sqlite3_column_int(stmt, 5) * 1000) / total;
                r.fc_rate = (sqlite3_column_int(stmt, 6) * 1000) / total;
                rows.push_back(r);
            }
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return rows;
    }

    auto load_local_chart_ranking(db* d, const local_score_scope& scope, int music_id, int diff, int limit) -> std::vector<local_score_row>
    {
        auto rows = std::vector<local_score_row> {};
        if (!d || music_id < 0 || diff < 0 || diff >= 5 || limit <= 0)
            return rows;

        constexpr char kSql[] =
            "SELECT s.iidx_id, COALESCE(p.dj_name, ''), s.ex_score, s.clear_flg, s.miss_num,"
            "  COALESCE(p.pid, 0), COALESCE(p.sgrade, -1), COALESCE(p.dgrade, -1),"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_head ELSE COALESCE(p.qpro_head, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_hair ELSE COALESCE(p.qpro_hair, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_face ELSE COALESCE(p.qpro_face, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_hand ELSE COALESCE(p.qpro_hand, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_body ELSE COALESCE(p.qpro_body, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 THEN s.qpro_back ELSE COALESCE(p.qpro_back, 0) END,"
            "  CASE WHEN s.qpro_valid != 0 OR COALESCE(p.qpro_valid, 0) != 0 THEN 1 ELSE 0 END"
            " FROM local_scores s"
            " LEFT JOIN local_players p ON p.iidx_id = s.iidx_id"
            " WHERE s.chart_hash=?1 AND s.play_style=?2 AND s.is_battle=?3"
            "   AND s.music_id=?4 AND s.diff=?5 AND (s.ex_score > 0 OR s.clear_flg > 0)"
            " ORDER BY s.ex_score DESC, s.clear_flg DESC, s.updated_at ASC"
            " LIMIT ?6;";

        auto* mutex = sqlite3_db_mutex(d->handle);
        sqlite3_mutex_enter(mutex);

        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(d->handle, kSql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, scope.chart_hash.data(), static_cast<int>(scope.chart_hash.size()), SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, scope.play_style);
            sqlite3_bind_int(stmt, 3, scope.is_battle);
            sqlite3_bind_int(stmt, 4, music_id);
            sqlite3_bind_int(stmt, 5, diff);
            sqlite3_bind_int(stmt, 6, limit);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                local_score_row r;
                r.iidx_id = read_text_col(stmt, 0);
                r.dj_name = read_text_col(stmt, 1);
                r.chart_hash = scope.chart_hash;
                r.chart_set = scope.chart_set;
                r.play_style = scope.play_style;
                r.is_battle = scope.is_battle;
                r.music_id = music_id;
                r.diff = diff;
                r.ex_score = sqlite3_column_int(stmt, 2);
                r.clear_flg = sqlite3_column_int(stmt, 3);
                r.miss_num = sqlite3_column_int(stmt, 4);
                r.pid = sqlite3_column_int(stmt, 5);
                r.sgrade = sqlite3_column_int(stmt, 6);
                r.dgrade = sqlite3_column_int(stmt, 7);
                for (int i = 0; i < 6; ++i)
                    r.qpro[i] = sqlite3_column_int(stmt, 8 + i);
                r.has_qpro = (sqlite3_column_int(stmt, 14) != 0);
                rows.push_back(std::move(r));
            }
            sqlite3_finalize(stmt);
        }

        sqlite3_mutex_leave(mutex);
        return rows;
    }
}
