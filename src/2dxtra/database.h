#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace database
{
    inline constexpr int builtin_set_count = 6;

    struct chart_row
    {
        int chart_set; // 0-2: upstream Kiraku/Kichiku/All-Scratch; 3-5: experimental variants
        int music_id;
        int difficulty; // 0..9 (loader chart index)
        std::string hash; // sha256 of the mutated chart (also its id)
        std::uint32_t notes; // note count of the mutated chart
        int radar[6]; // notes, peak, scratch, soflan, charge, chord
        std::vector<std::uint8_t> data;  // mutated chart binary
    };

    struct pulled_chart
    {
        std::string   hash;
        std::uint32_t notes;
    };

    struct local_score_scope
    {
        std::string chart_hash; // "" = stock chart, sha256 = 2dxtra custom/mutated chart (charts.hash)
        int chart_set = -1;     // -1 = stock chart, >=0 = chart_set.id
        int play_style = 1;     // 0 = SP, 1 = DP
        int is_battle = 1;      // 0 = normal, 1 = DOUBLE BATTLE
    };

    struct local_player_row
    {
        std::string iidx_id;
        std::string dj_name;
        int pid = 0;
        int sgrade = -1;
        int dgrade = -1;
        int qpro[6] = { 0, 0, 0, 0, 0, 0 }; // head, hair, face, hand, body, back
        bool has_qpro = false;
    };

    struct local_score_row
    {
        std::string iidx_id;
        std::string dj_name;
        std::string chart_hash;
        int chart_set = -1;
        int play_style = 1;
        int is_battle = 1;
        int pid = 0;
        int sgrade = -1;
        int dgrade = -1;
        int qpro[6] = { 0, 0, 0, 0, 0, 0 }; // head, hair, face, hand, body, back
        bool has_qpro = false;
        int music_id = 0;
        int diff = 0;
        int ex_score = 0;
        int clear_flg = 0;
        int miss_num = -1;
        std::uint64_t option1 = 0;
        std::uint64_t option2 = 0;
        std::vector<std::uint8_t> ghost;
        std::vector<std::uint8_t> ghost_gauge;
        std::int64_t updated_at = 0;
    };

    struct local_crate_row
    {
        int music_id = 0;
        int diff = 0;
        int clear_rate = -1;
        int fc_rate = -1;
        int hard_rate = -1;
        int exh_rate = -1;
    };

    struct db;

    using setting_value = std::variant<std::int64_t, double, std::string>;
    using settings_t = std::vector<std::pair<std::string, setting_value>>;

    auto open(const char* path) -> db*;
    auto close(db*) -> void;
    auto lookup(db*, int chart_set, int music_id, int difficulty, const std::string& orig_hash) -> std::optional<chart_row>;
    auto insert(db*, const chart_row& row, const std::string& orig_hash) -> void;
    auto pull(db*, int chart_set, int music_id, int difficulty, std::uint8_t* dst, std::size_t capacity) -> std::optional<pulled_chart>;
    auto list_sets(db*) -> std::vector<std::pair<int, std::string>>;
    auto charts_for_set(db*, int chart_set) -> std::vector<chart_row>;
    auto exists(db*, const std::string& hash) -> bool;
    auto chart_count(db*) -> std::size_t;
    void flush(db*);
    auto load_settings(db*) -> settings_t;
    auto save_settings(db*, const settings_t&) -> bool;

    auto upsert_local_player(db*, const local_player_row& player) -> bool;
    auto upsert_local_score(db*, const local_score_row& row) -> bool;
    auto migrate_local_scores(db*, const local_player_row& player, const local_score_scope& scope, const std::vector<local_score_row>& rows) -> std::size_t;
    auto load_local_scores_for_player(db*, const std::string& iidx_id, const local_score_scope& scope) -> std::vector<local_score_row>;
    auto load_local_score_detail(db*, const std::string& iidx_id, const local_score_scope& scope, int music_id, int diff) -> std::optional<local_score_row>;
    auto load_local_store_tops(db*, const local_score_scope& scope) -> std::vector<local_score_row>;
    auto load_local_crates(db*, const local_score_scope& scope) -> std::vector<local_crate_row>;
    auto load_local_chart_ranking(db*, const local_score_scope& scope, int music_id, int diff, int limit = 9) -> std::vector<local_score_row>;
}
