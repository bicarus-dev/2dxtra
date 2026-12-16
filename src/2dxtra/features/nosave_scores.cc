#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <windows.h>
#ifdef _MSC_VER
#include <intrin.h>
#endif
#include <meta.h>
#include <safetyhook.hpp>
#include "../chart_set.h"
#include "../database.h"
#include "../game.h"
#include "../log.h"
#include "../hooks/chart_load_hook.h"
#include "../hooks/score_invalidator_hook.h"
#include "nosave_scores.h"

namespace iidxtra::nosave_scores
{
	bool enabled = false;
	int storage_mode = STORAGE_LOCAL;

	namespace
	{
		constexpr std::size_t STYLE_COUNT = 2;
		constexpr std::size_t PLAYER_COUNT = 2;
		constexpr std::size_t DIFF_COUNT = 5;
		constexpr std::size_t CRATE_DIFF_COUNT = 10;
		constexpr std::size_t MAX_SHOP_RANK_ENTRIES = 9;
		constexpr std::size_t GHOST_BYTES = 0x40;
		constexpr std::size_t GHOST_GAUGE_BYTES = 0x300;
		constexpr std::int32_t GHOST_GAUGE_SAMPLES = 384;

		// Offsets immediately preceding SCORES_P1/SCORES_P2 within each player block
		// (invariant across game builds whose pre-play-log player block size differs).
		constexpr std::uintptr_t PLAY_LOG_BEFORE_SCORES = 0x7824;
		constexpr std::uintptr_t APPOINT_BASE_BEFORE_SCORES = 0x6F4C;
		constexpr std::uintptr_t APPOINT_CLFLG_BEFORE_SCORES = 0x6F48;
		constexpr std::uintptr_t APPOINT_NAME_BEFORE_SCORES = 0x6F44;
		constexpr std::uintptr_t APPOINT_IIDX_ID_BEFORE_SCORES = 0x6F3C;
		constexpr std::uintptr_t APPOINT_TYPES_BEFORE_SCORES = 0x6F2C;
		constexpr std::uintptr_t APPOINT_ACTIVE_SLOT_BEFORE_SCORES = 0x6F1C;
		constexpr std::uintptr_t APPOINT_STATUS_BEFORE_SCORES = 0x6F18;
		constexpr std::uintptr_t APPOINT_SDATA_GHOST_BEFORE_SCORES = 0x6F17;
		constexpr std::uintptr_t APPOINT_MYDATA_GHOST_BEFORE_SCORES = 0x6ED7;
		constexpr std::uintptr_t APPOINT_SDATA_GAUGE_BEFORE_SCORES = 0x6E96;
		constexpr std::uintptr_t APPOINT_MYDATA_GAUGE_BEFORE_SCORES = 0x6B96;
		constexpr std::uintptr_t APPOINT_SDATA_LEN_BEFORE_SCORES = 0x6894;
		constexpr std::uintptr_t APPOINT_MYDATA_LEN_BEFORE_SCORES = 0x6890;
		constexpr std::uintptr_t APPOINT_SDATA_GAUGE_LEN_BEFORE_SCORES = 0x688C;
		constexpr std::uintptr_t APPOINT_MYDATA_GAUGE_LEN_BEFORE_SCORES = 0x6888;
		constexpr std::uintptr_t APPOINT_SDATA_OPT1_BEFORE_SCORES = 0x6884;
		constexpr std::uintptr_t APPOINT_SDATA_OPT2_BEFORE_SCORES = 0x687C;
		constexpr std::uintptr_t APPOINT_SDATA_OPT_VALID_BEFORE_SCORES = 0x6874;
		constexpr std::uintptr_t APPOINT_MYDATA_OPT1_BEFORE_SCORES = 0x686C;
		constexpr std::uintptr_t APPOINT_MYDATA_OPT2_BEFORE_SCORES = 0x6864;
		constexpr std::uintptr_t APPOINT_MYDATA_OPT_VALID_BEFORE_SCORES = 0x685C;
		constexpr std::uintptr_t APPOINT_RANK_VALID_BEFORE_SCORES = 0x685B;
		constexpr std::uintptr_t APPOINT_EXTRA_BEFORE_SCORES = 0x6858;
		constexpr std::size_t APPOINT_EXTRA_BYTES = 0x4E48;
		constexpr std::uintptr_t APPOINT_TOP_QPRO_BEFORE_SCORES = 0x1A38;
		constexpr std::uintptr_t APPOINT_TOP_QPRO_VALID_BEFORE_SCORES = 0x1A20;
		constexpr std::uintptr_t APPOINT_GSTATUS1_BEFORE_SCORES = 0x1A14;
		constexpr std::uintptr_t APPOINT_GSTATUS2_BEFORE_SCORES = 0x19C8;
		constexpr std::uintptr_t APPOINT_SUBRIVALS_BEFORE_SCORES = 0x19C4;
		constexpr std::size_t APPOINT_SUBRIVALS_BYTES = 0x388;
		constexpr std::uintptr_t APPOINT_SUBRIVALS_VALID_BEFORE_SCORES = 0x0494;
		constexpr std::uintptr_t SHOPDATA_PREV_RANK_BEFORE_SCORES = 0x0490;
		constexpr std::uintptr_t SHOPDATA_RANK_BEFORE_SCORES = 0x048C;
		constexpr std::uintptr_t SHOPDATA_VALID_BEFORE_SCORES = 0x0488;
		constexpr std::uintptr_t RANKLIST_ENTRIES_BEFORE_SCORES = 0x0484;
		constexpr std::uintptr_t RANKLIST_TOTAL_USER_BEFORE_SCORES = 0x0094;
		constexpr std::uintptr_t RANKLIST_META_VALID_BEFORE_SCORES = 0x0068;
		constexpr std::uintptr_t REG_DONE_BEFORE_SCORES = 0x0004;
		constexpr std::uintptr_t PLAYER_BLOCK_DJ_NAME_OFFSET = 0x20;
		constexpr std::uintptr_t PLAYER_BLOCK_PID_OFFSET = 0x28;
		constexpr std::uintptr_t PLAYER_BLOCK_SGID_OFFSET = 0x3C;
		constexpr std::uintptr_t PLAYER_BLOCK_DGID_OFFSET = 0x40;
		constexpr std::uintptr_t PLAYER_BLOCK_QPRO_VALID_OFFSET = 0x45D0;
		constexpr std::uintptr_t PLAYER_BLOCK_QPRO_DATA_OFFSET = 0x45D4;

		struct crate_entry_t
		{
			std::array<std::int32_t, CRATE_DIFF_COUNT> clear;
			std::array<std::int32_t, CRATE_DIFF_COUNT> fc;
			std::array<std::int32_t, CRATE_DIFF_COUNT> hard;
			std::array<std::int32_t, CRATE_DIFF_COUNT> exh;

			crate_entry_t()
			{
				clear.fill(-1);
				fc.fill(-1);
				hard.fill(-1);
				exh.fill(-1);
			}
		};

		struct store_top_entry_t
		{
			std::array<std::int32_t, DIFF_COUNT> score {};
			std::array<std::int8_t, DIFF_COUNT> clear {};
			std::array<std::array<char, 8>, DIFF_COUNT> name {};
			bool populated = false;
		};

		struct sub_rival_entry_t
		{
			std::array<std::int32_t, DIFF_COUNT> rival_id;
			std::array<std::int32_t, DIFF_COUNT> score;
			std::array<std::int8_t, DIFF_COUNT> clear;
			std::array<bool, DIFF_COUNT> has_diff;
			bool populated = false;

			sub_rival_entry_t()
			{
				rival_id.fill(-1);
				score.fill(0);
				clear.fill(0);
				has_diff.fill(false);
			}
		};

		// 0x70-byte shop ranking entry stored immediately before SCORES_P1/SCORES_P2 (9 entries).
		struct shop_rank_entry_t
		{
			std::int32_t rnum;     // +0x00
			char iidx_id[16];      // +0x04
			char name[8];          // +0x14
			std::int32_t score;    // +0x1C
			std::int32_t clflg;    // +0x20
			std::int32_t pid;      // +0x24
			std::int32_t sgrade;   // +0x28
			std::int32_t dgrade;   // +0x2C
			std::int32_t achieve;  // +0x30
			char opname[32];       // +0x34
			std::int32_t head;     // +0x54
			std::int32_t hair;     // +0x58
			std::int32_t face;     // +0x5C
			std::int32_t hand;     // +0x60
			std::int32_t body;     // +0x64
			std::int32_t back;     // +0x68
			std::uint8_t my_flg;   // +0x6C
			std::uint8_t valid;    // +0x6D
			std::uint8_t pad[2];   // +0x6E
		};
		static_assert(sizeof(shop_rank_entry_t) == 0x70);
		static_assert(offsetof(shop_rank_entry_t, iidx_id) == 0x04);
		static_assert(offsetof(shop_rank_entry_t, name) == 0x14);
		static_assert(offsetof(shop_rank_entry_t, score) == 0x1C);
		static_assert(offsetof(shop_rank_entry_t, opname) == 0x34);
		static_assert(offsetof(shop_rank_entry_t, head) == 0x54);
		static_assert(offsetof(shop_rank_entry_t, hand) == 0x60);
		static_assert(offsetof(shop_rank_entry_t, body) == 0x64);
		static_assert(offsetof(shop_rank_entry_t, back) == 0x68);
		static_assert(offsetof(shop_rank_entry_t, my_flg) == 0x6C);
		static_assert(offsetof(shop_rank_entry_t, valid) == 0x6D);

		// Subset of the player play-log struct copied into the music.nosave task payload.
		struct nosave_play_log_t
		{
			char iidx_id[16];                   // +0x00 -> v17+0x20 (32)
			std::int32_t music_id;              // +0x10 -> v17+0x30 (48)
			std::int32_t play_style;            // +0x14 -> v17+0x34 (52)
			std::int32_t note_id;               // +0x18 -> v17+0x38 (56)
			std::uint8_t is_use_card;           // +0x1C -> v17+0x3C (60)
			std::uint8_t pad_1D[3];
			std::int32_t ex_score;              // +0x20 -> v17+0x40 (64)
			std::int32_t pgreat_num;            // +0x24 -> v17+0x44 (68)
			std::int32_t great_num;             // +0x28 -> v17+0x48 (72)
			std::int32_t clear_flg;             // +0x2C -> v17+0x4C (76)
			std::int32_t miss_num;              // +0x30 -> v17+0x50 (80)
			std::uint8_t pad_34[0x14];          // +0x34..+0x47
			std::uint64_t option1;              // +0x48 -> v17+0x68 (104)
			std::uint64_t option2;              // +0x50 -> v17+0x70 (112)
			std::uint32_t dj_level;             // +0x58 -> v17+0x78 (120)
			std::uint8_t ghost[GHOST_BYTES];    // +0x5C -> v17+0x7C (124)
			std::uint8_t ghost_gauge[GHOST_GAUGE_BYTES]; // +0x9C -> v17+0xBC (188)
		};
		static_assert(offsetof(nosave_play_log_t, music_id) == 0x10);
		static_assert(offsetof(nosave_play_log_t, ex_score) == 0x20);
		static_assert(offsetof(nosave_play_log_t, clear_flg) == 0x2C);
		static_assert(offsetof(nosave_play_log_t, miss_num) == 0x30);
		static_assert(offsetof(nosave_play_log_t, option1) == 0x48);
		static_assert(offsetof(nosave_play_log_t, option2) == 0x50);
		static_assert(offsetof(nosave_play_log_t, ghost) == 0x5C);
		static_assert(offsetof(nosave_play_log_t, ghost_gauge) == 0x9C);

		using avs_get_ctx_fn = void* (*)(void* node);
		using avs_find_child_fn = void* (*)(void* ctx, void* parent, const char* name);
		using avs_next_node_fn = void* (*)(void* node, int mode);
		using avs_read_data_fn = int (*)(void* node, int type, void* dst, std::uint32_t bytes);
		using xrpc_read_attr_fn = int (*)(void* ctx, void* node, int prop_type, const char* attr, void* out);
		using xrpc_read_str_attr_fn = bool (*)(void* ctx, void* node, const char* attr, char* out, int buf_size);
		using xrpc_write_int_attr_fn = std::int64_t (*)(void* ctx, void* node, const char* attr, std::uint32_t value);
		using get_player_options_fn = void* (*)();
		using is_battle_mode_fn = bool (*)(void* options);
		using calc_djpt_fn = std::uint32_t (*)(int ex, int lamp, int grade);
		using get_result_miss_fn = std::int32_t (*)(std::uint32_t side);

		avs_get_ctx_fn avs_get_ctx = nullptr;
		avs_find_child_fn avs_find_child = nullptr;
		avs_next_node_fn avs_next_node = nullptr;
		avs_read_data_fn avs_read_data = nullptr;

		SafetyHookInline getrank_resp_hook {};
		SafetyHookInline getranksub_resp_hook {};
		SafetyHookInline crate_resp_hook {};
		SafetyHookInline queue_nosave_hook {};
		SafetyHookInline nosave_req_hook {};
		SafetyHookInline nosave_resp_hook {};
		SafetyHookInline nosave_complete_hook {};
		SafetyHookInline queue_appoint_hook {};
		SafetyHookInline appoint_req_hook {};
		SafetyHookInline get_player_score_hook {};
		SafetyHookInline get_rival_score_hook {};
		SafetyHookInline get_sub_rival_score_hook {};
		SafetyHookInline get_store_top_hook {};
		SafetyHookInline get_clear_rate_hook {};
		SafetyHookInline get_fc_rate_hook {};
		SafetyHookInline get_hc_rate_hook {};
		SafetyHookInline get_exh_rate_hook {};
		SafetyHookInline is_battle_mode_hook {};
		SafetyHookInline rival_rank_calc_hook {};
		SafetyHookInline mselect_store_top_hook {};
		SafetyHookInline score_data_calc_hook {};
		SafetyHookInline mselect_grade_hook {};
		SafetyHookInline score_class_border_hook {};

		bool hooks_installed = false;
		database::db* storage_db = nullptr;
		std::atomic<bool> server_ns_supported { false };
		std::atomic<bool> pending_appoint_nosave { false };
		std::atomic<bool> reg_dispatch_queued_db { false };
		std::atomic<bool> pending_nosave_waiting[PLAYER_COUNT] { false, false };
		std::atomic<bool> pending_nosave_invalidated[PLAYER_COUNT] { false, false };
		std::atomic<int> last_nosave_side { -1 };

		std::mutex data_mutex {};
		std::unordered_map<std::int32_t, bm2dx::game_score_t> player_ns[PLAYER_COUNT][STYLE_COUNT];
		std::unordered_map<std::int32_t, bm2dx::game_score_t> rival_ns[PLAYER_COUNT][STYLE_COUNT][bm2dx::MAX_RIVALS];
		std::unordered_map<std::int32_t, sub_rival_entry_t> sub_rival_ns[PLAYER_COUNT][STYLE_COUNT][bm2dx::MAX_RIVALS];
		std::unordered_map<std::int32_t, store_top_entry_t> top_ns[PLAYER_COUNT][STYLE_COUNT];
		std::unordered_map<std::int32_t, crate_entry_t> crate_ns {};

		std::unordered_map<std::int32_t, bm2dx::game_score_t> server_player_ns[PLAYER_COUNT][STYLE_COUNT];
		std::unordered_map<std::int32_t, bm2dx::game_score_t> server_rival_ns[PLAYER_COUNT][STYLE_COUNT][bm2dx::MAX_RIVALS];
		std::unordered_map<std::int32_t, sub_rival_entry_t> server_sub_rival_ns[PLAYER_COUNT][STYLE_COUNT][bm2dx::MAX_RIVALS];
		std::unordered_map<std::int32_t, store_top_entry_t> server_top_ns[PLAYER_COUNT][STYLE_COUNT];
		std::unordered_map<std::int32_t, crate_entry_t> server_crate_ns {};

		auto resolve_avs_exports() -> bool
		{
			if (avs_get_ctx && avs_find_child && avs_next_node && avs_read_data)
				return true;

			auto* const avs = GetModuleHandleA("avs2-core.dll");
			if (avs == nullptr)
				return false;

			avs_get_ctx = reinterpret_cast<avs_get_ctx_fn>(GetProcAddress(avs, "XCgsqzn00000ae"));
			avs_find_child = reinterpret_cast<avs_find_child_fn>(GetProcAddress(avs, "XCgsqzn00000a1"));
			avs_next_node = reinterpret_cast<avs_next_node_fn>(GetProcAddress(avs, "XCgsqzn00000a6"));
			avs_read_data = reinterpret_cast<avs_read_data_fn>(GetProcAddress(avs, "XCgsqzn00000ab"));

			return avs_get_ctx && avs_find_child && avs_next_node && avs_read_data;
		}

		auto is_native_battle_enabled() -> bool
		{
			if (!bm2dx::addr || bm2dx::addr->GET_PLAYER_OPTIONS == nullptr || bm2dx::addr->IS_BATTLE_MODE_FN == nullptr)
				return false;

			auto* const options = reinterpret_cast<get_player_options_fn>(bm2dx::addr->GET_PLAYER_OPTIONS)();
			if (options == nullptr)
				return false;

			if (is_battle_mode_hook)
				return is_battle_mode_hook.call<bool>(options);

			return reinterpret_cast<is_battle_mode_fn>(bm2dx::addr->IS_BATTLE_MODE_FN)(options);
		}

		auto is_battle_display_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || ret_addr == nullptr)
				return false;

			auto const* const target = static_cast<const std::uint8_t*>(ret_addr);
			for (auto const* allowed : bm2dx::addr->BATTLE_SCORE_DISPLAY_RETURNS)
			{
				if (allowed != nullptr && allowed == target)
					return true;
			}

			return false;
		}

		auto is_battle_pacemaker_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || ret_addr == nullptr)
				return false;

			auto const* const target = static_cast<const std::uint8_t*>(ret_addr);
			for (auto const* allowed : bm2dx::addr->BATTLE_PACEMAKER_RETURNS)
			{
				if (allowed != nullptr && allowed == target)
					return true;
			}

			return false;
		}

		auto is_result_mybest_score_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || bm2dx::addr->RESULT_MYBEST_SCORE_RETURN == nullptr || ret_addr == nullptr)
				return false;

			return static_cast<const std::uint8_t*>(ret_addr) == bm2dx::addr->RESULT_MYBEST_SCORE_RETURN;
		}

		auto is_result_rival_score_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || bm2dx::addr->RESULT_RIVAL_SCORE_RETURN == nullptr || ret_addr == nullptr)
				return false;

			return static_cast<const std::uint8_t*>(ret_addr) == bm2dx::addr->RESULT_RIVAL_SCORE_RETURN;
		}

		auto is_result_rival_entry_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || bm2dx::addr->RESULT_RIVAL_ENTRY_RETURN == nullptr || ret_addr == nullptr)
				return false;

			return static_cast<const std::uint8_t*>(ret_addr) == bm2dx::addr->RESULT_RIVAL_ENTRY_RETURN;
		}

		auto is_result_sub_rival_return(const void* ret_addr) -> bool
		{
			if (!bm2dx::addr || bm2dx::addr->RESULT_SUB_RIVAL_RETURN == nullptr || ret_addr == nullptr)
				return false;

			return static_cast<const std::uint8_t*>(ret_addr) == bm2dx::addr->RESULT_SUB_RIVAL_RETURN;
		}

		auto scores_base_for_side(const int side) -> std::uint8_t*
		{
			if (!bm2dx::addr || bm2dx::addr->SCORES_P1 == nullptr || bm2dx::addr->SCORES_P2 == nullptr ||
				side < 0 || side >= static_cast<int>(PLAYER_COUNT))
			{
				return nullptr;
			}

			auto const stride = static_cast<std::uintptr_t>(bm2dx::addr->SCORES_P2 - bm2dx::addr->SCORES_P1);
			return bm2dx::addr->SCORES_P1 + static_cast<std::size_t>(side) * stride;
		}

		auto player_block_for_side(const int side) -> std::uint8_t*
		{
			if (!bm2dx::addr || bm2dx::addr->PLAYER_BLOCK == nullptr ||
				side < 0 || side >= static_cast<int>(PLAYER_COUNT))
			{
				return nullptr;
			}

			auto const stride = static_cast<std::uintptr_t>(bm2dx::addr->SCORES_P2 - bm2dx::addr->SCORES_P1);
			return bm2dx::addr->PLAYER_BLOCK + static_cast<std::size_t>(side) * stride;
		}

		auto resolve_nosave_side(const std::uintptr_t task_payload) -> int
		{
			if (task_payload != 0)
			{
				auto const* const payload_id = reinterpret_cast<const char*>(task_payload);
				for (int side = 0; side < static_cast<int>(PLAYER_COUNT); ++side)
				{
					auto const* const pb = player_block_for_side(side);
					if (pb != nullptr && payload_id[0] != '\0' &&
						std::strncmp(payload_id, reinterpret_cast<const char*>(pb), 16) == 0)
					{
						return side;
					}
				}
			}

			auto const fallback = last_nosave_side.load(std::memory_order_acquire);
			if (fallback >= 0 && fallback < static_cast<int>(PLAYER_COUNT))
				return fallback;

			if (bm2dx::state != nullptr)
				return bm2dx::state->p1_active ? 0 : (bm2dx::state->p2_active ? 1 : -1);

			return -1;
		}

		auto reset_shop_ranking_state(const int side) -> void
		{
			auto* const sb = scores_base_for_side(side);
			if (sb == nullptr)
				return;

			*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_PREV_RANK_BEFORE_SCORES) = -1;
			*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_RANK_BEFORE_SCORES) = -1;
			*reinterpret_cast<std::uint8_t*>(sb - SHOPDATA_VALID_BEFORE_SCORES) = 0;

			auto* const entries = reinterpret_cast<shop_rank_entry_t*>(sb - RANKLIST_ENTRIES_BEFORE_SCORES);
			std::memset(entries, 0, MAX_SHOP_RANK_ENTRIES * sizeof(shop_rank_entry_t));
			for (std::size_t i = 0; i < MAX_SHOP_RANK_ENTRIES; ++i)
				entries[i].rnum = -1;

			std::memset(sb - RANKLIST_TOTAL_USER_BEFORE_SCORES, 0, 0x30u);
			*reinterpret_cast<std::uint8_t*>(sb - REG_DONE_BEFORE_SCORES) = 0;
		}

		auto mark_nosave_done(const int side) -> void
		{
			if (side < 0 || side >= static_cast<int>(PLAYER_COUNT))
				return;

			pending_nosave_waiting[side].store(false, std::memory_order_release);
			if (auto* const sb = scores_base_for_side(side))
			{
				std::atomic_thread_fence(std::memory_order_release);
				*reinterpret_cast<std::uint8_t*>(sb - REG_DONE_BEFORE_SCORES) = 1;
			}
		}

		auto is_local_storage() -> bool
		{
			return storage_mode == STORAGE_LOCAL;
		}

		auto read_bounded_cstr(const char* ptr, const std::size_t max_len) -> std::string
		{
			if (ptr == nullptr || max_len == 0)
				return {};

			std::size_t len = 0;
			while (len < max_len && ptr[len] != '\0')
				++len;
			return std::string(ptr, len);
		}

		auto read_player_id(const int side) -> std::string
		{
			auto const* const pb = player_block_for_side(side);
			if (pb == nullptr)
				return {};

			auto id = read_bounded_cstr(reinterpret_cast<const char*>(pb), 16);
			if (id.empty() || id == "DUMMY")
				return {};
			return id;
		}

		auto read_player_name(const int side) -> std::string
		{
			auto const* const pb = player_block_for_side(side);
			if (pb == nullptr)
				return {};

			return read_bounded_cstr(reinterpret_cast<const char*>(pb + PLAYER_BLOCK_DJ_NAME_OFFSET), 8);
		}

		auto stock_double_battle_scope() -> database::local_score_scope
		{
			return {
				.chart_hash = {},
				.chart_set = -1,
				.play_style = static_cast<int>(bm2dx::play_style::DP),
				.is_battle = 1,
			};
		}

		auto read_player_profile(const int side, const std::string& override_id = {}) -> database::local_player_row
		{
			database::local_player_row p;
			p.iidx_id = !override_id.empty() ? override_id : read_player_id(side);
			auto const* const pb = player_block_for_side(side);
			if (pb == nullptr)
				return p;

			p.dj_name = read_bounded_cstr(reinterpret_cast<const char*>(pb + PLAYER_BLOCK_DJ_NAME_OFFSET), 8);
			p.pid = *reinterpret_cast<const std::int32_t*>(pb + PLAYER_BLOCK_PID_OFFSET);
			p.sgrade = *reinterpret_cast<const std::int32_t*>(pb + PLAYER_BLOCK_SGID_OFFSET);
			p.dgrade = *reinterpret_cast<const std::int32_t*>(pb + PLAYER_BLOCK_DGID_OFFSET);
			if (*reinterpret_cast<const std::uint8_t*>(pb + PLAYER_BLOCK_QPRO_VALID_OFFSET) != 0)
			{
				auto const* const q = reinterpret_cast<const std::int32_t*>(pb + PLAYER_BLOCK_QPRO_DATA_OFFSET);
				for (int i = 0; i < 6; ++i)
					p.qpro[i] = q[i];
				p.has_qpro = true;
			}
			return p;
		}

		auto load_local_crates_locked() -> void
		{
			crate_ns.clear();
			if (storage_db == nullptr)
				return;

			auto const rows = database::load_local_crates(storage_db, stock_double_battle_scope());
			for (auto const& r : rows)
			{
				if (r.music_id < 0 || r.diff < 0 || r.diff >= static_cast<int>(DIFF_COUNT))
					continue;

				auto const dp_clid = static_cast<std::size_t>(5 + r.diff);
				auto& entry = crate_ns[r.music_id];
				entry.clear[dp_clid] = r.clear_rate;
				entry.fc[dp_clid] = r.fc_rate;
				entry.hard[dp_clid] = r.hard_rate;
				entry.exh[dp_clid] = r.exh_rate;
			}
		}

		auto load_local_tops_for_side_locked(const int side) -> void
		{
			if (side < 0 || side >= static_cast<int>(PLAYER_COUNT))
				return;

			for (std::size_t s = 0; s < STYLE_COUNT; ++s)
				top_ns[side][s].clear();

			if (storage_db == nullptr)
				return;

			auto const tops = database::load_local_store_tops(storage_db, stock_double_battle_scope());
			for (auto const& r : tops)
			{
				if (r.music_id < 0 || r.diff < 0 || r.diff >= static_cast<int>(DIFF_COUNT))
					continue;

				auto const d = static_cast<std::size_t>(r.diff);
				auto& entry = top_ns[side][1][r.music_id];
				entry.score[d] = r.ex_score;
				entry.clear[d] = static_cast<std::int8_t>(std::clamp(r.clear_flg, 0, 7));
				entry.name[d].fill('\0');
				auto const copy_len = std::min(r.dj_name.size(), entry.name[d].size() - 1);
				if (copy_len > 0)
					std::memcpy(entry.name[d].data(), r.dj_name.data(), copy_len);
				entry.populated = true;
			}
		}

		auto load_local_side_locked(const int side) -> std::size_t
		{
			if (side < 0 || side >= static_cast<int>(PLAYER_COUNT))
				return 0;

			for (std::size_t s = 0; s < STYLE_COUNT; ++s)
			{
				player_ns[side][s].clear();
				top_ns[side][s].clear();
				for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
				{
					rival_ns[side][s][r].clear();
					sub_rival_ns[side][s][r].clear();
				}
			}

			if (storage_db == nullptr)
				return 0;

			auto const profile = read_player_profile(side);
			if (profile.iidx_id.empty())
				return 0;

			if (!profile.dj_name.empty() || profile.has_qpro)
				database::upsert_local_player(storage_db, profile);

			auto const rows = database::load_local_scores_for_player(storage_db, profile.iidx_id, stock_double_battle_scope());
			for (auto const& r : rows)
			{
				if (r.music_id < 0 || r.diff < 0 || r.diff >= static_cast<int>(DIFF_COUNT))
					continue;

				auto const d = static_cast<std::size_t>(r.diff);
				auto& map = player_ns[side][1];
				auto it = map.find(r.music_id);
				if (it == map.end())
				{
					bm2dx::game_score_t fresh {};
					for (std::size_t i = 0; i < DIFF_COUNT; ++i)
						fresh.miss[i] = -1;
					it = map.emplace(r.music_id, fresh).first;
				}
				it->second.score[d] = r.ex_score;
				it->second.clear[d] = static_cast<std::int8_t>(std::clamp(r.clear_flg, 0, 7));
				it->second.miss[d] = r.miss_num;
				it->second.is_populated = 1;
			}

			load_local_tops_for_side_locked(side);
			return player_ns[side][1].size();
		}

		auto migrate_server_side_to_local_locked(const int side) -> std::size_t
		{
			if (storage_db == nullptr || side < 0 || side >= static_cast<int>(PLAYER_COUNT))
				return 0;

			auto const& src = server_player_ns[side][1];
			if (src.empty())
				return 0;

			auto const profile = read_player_profile(side);
			if (profile.iidx_id.empty())
				return 0;

			auto const scope = stock_double_battle_scope();
			std::vector<database::local_score_row> rows;
			rows.reserve(src.size() * 2);

			for (auto const& [mid, entry] : src)
			{
				if (!entry.is_populated || mid < 0)
					continue;

				for (std::size_t d = 0; d < DIFF_COUNT; ++d)
				{
					auto const ex = std::max(0, entry.score[d]);
					auto const lamp = std::clamp(static_cast<int>(entry.clear[d]), 0, 7);
					auto const miss = entry.miss[d];
					if (ex <= 0 && lamp <= 0 && miss < 0)
						continue;

					database::local_score_row r;
					r.iidx_id = profile.iidx_id;
					r.chart_hash = scope.chart_hash;
					r.chart_set = scope.chart_set;
					r.play_style = scope.play_style;
					r.is_battle = scope.is_battle;
					r.music_id = mid;
					r.diff = static_cast<int>(d);
					r.ex_score = ex;
					r.clear_flg = lamp;
					r.miss_num = miss;
					rows.push_back(std::move(r));
				}
			}

			if (rows.empty())
				return 0;

			auto const migrated = database::migrate_local_scores(storage_db, profile, scope, rows);
			if (migrated > 0)
			{
				log::print("[NoSave] Migrated {} server DOUBLE BATTLE score(s) into local SQLite (P{}, id={})",
					migrated, side + 1, profile.iidx_id);
			}
			return migrated;
		}

		auto sync_active_caches_locked() -> void
		{
			if (is_local_storage())
			{
				for (int side = 0; side < static_cast<int>(PLAYER_COUNT); ++side)
					migrate_server_side_to_local_locked(side);
				load_local_crates_locked();
				for (int side = 0; side < static_cast<int>(PLAYER_COUNT); ++side)
					load_local_side_locked(side);
				return;
			}

			crate_ns = server_crate_ns;
			for (std::size_t p = 0; p < PLAYER_COUNT; ++p)
			{
				for (std::size_t s = 0; s < STYLE_COUNT; ++s)
				{
					player_ns[p][s] = server_player_ns[p][s];
					top_ns[p][s] = server_top_ns[p][s];
					for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
					{
						rival_ns[p][s][r] = server_rival_ns[p][s][r];
						sub_rival_ns[p][s][r] = server_sub_rival_ns[p][s][r];
					}
				}
			}
		}

		auto populate_local_appoint(
			const int side,
			const std::int32_t mid,
			const std::int32_t clid,
			const std::int32_t* types,
			const bool load_local_mybest) -> void
		{
			auto* const sb = scores_base_for_side(side);
			if (sb == nullptr)
				return;

			*reinterpret_cast<std::int32_t*>(sb - APPOINT_BASE_BEFORE_SCORES) = -1;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_CLFLG_BEFORE_SCORES) = 0;
			std::memset(sb - APPOINT_NAME_BEFORE_SCORES, 0, 8u);
			std::memset(sb - APPOINT_IIDX_ID_BEFORE_SCORES, 0, 16u);
			if (types != nullptr)
			{
				*reinterpret_cast<std::int32_t*>(sb - APPOINT_TYPES_BEFORE_SCORES) = types[0];
				*reinterpret_cast<std::int32_t*>(sb - APPOINT_TYPES_BEFORE_SCORES + 4) = types[1];
			}
			else
			{
				*reinterpret_cast<std::int32_t*>(sb - APPOINT_TYPES_BEFORE_SCORES) = 0;
				*reinterpret_cast<std::int32_t*>(sb - APPOINT_TYPES_BEFORE_SCORES + 4) = 0;
			}
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_ACTIVE_SLOT_BEFORE_SCORES) = 0;

			std::memset(sb - APPOINT_SDATA_GHOST_BEFORE_SCORES, 0, GHOST_BYTES);
			std::memset(sb - APPOINT_MYDATA_GHOST_BEFORE_SCORES, 0, GHOST_BYTES);
			std::memset(sb - APPOINT_SDATA_GAUGE_BEFORE_SCORES, 0, GHOST_GAUGE_BYTES);
			std::memset(sb - APPOINT_MYDATA_GAUGE_BEFORE_SCORES, 0, GHOST_GAUGE_BYTES);
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_SDATA_LEN_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_MYDATA_LEN_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_SDATA_GAUGE_LEN_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_MYDATA_GAUGE_LEN_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint64_t*>(sb - APPOINT_SDATA_OPT1_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint64_t*>(sb - APPOINT_SDATA_OPT2_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint8_t*>(sb - APPOINT_SDATA_OPT_VALID_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint64_t*>(sb - APPOINT_MYDATA_OPT1_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint64_t*>(sb - APPOINT_MYDATA_OPT2_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint8_t*>(sb - APPOINT_MYDATA_OPT_VALID_BEFORE_SCORES) = 0;
			*reinterpret_cast<std::uint8_t*>(sb - APPOINT_RANK_VALID_BEFORE_SCORES) = 0;
			std::memset(sb - APPOINT_EXTRA_BEFORE_SCORES, 0, APPOINT_EXTRA_BYTES);
			std::memset(sb - APPOINT_SUBRIVALS_BEFORE_SCORES, 0, APPOINT_SUBRIVALS_BYTES);
			*reinterpret_cast<std::uint8_t*>(sb - APPOINT_SUBRIVALS_VALID_BEFORE_SCORES) = 0;

			if (load_local_mybest && storage_db != nullptr && mid >= 0 && clid >= 0)
			{
				auto const iidx_id = read_player_id(side);
				auto const diff = clid % 5;
				if (!iidx_id.empty())
				{
					if (auto const detail = database::load_local_score_detail(storage_db, iidx_id, stock_double_battle_scope(), mid, diff))
					{
						if (detail->ghost.size() == GHOST_BYTES)
						{
							std::memcpy(sb - APPOINT_MYDATA_GHOST_BEFORE_SCORES, detail->ghost.data(), GHOST_BYTES);
							*reinterpret_cast<std::int32_t*>(sb - APPOINT_MYDATA_LEN_BEFORE_SCORES) =
								static_cast<std::int32_t>(GHOST_BYTES);
						}
						if (detail->ghost_gauge.size() == GHOST_GAUGE_BYTES)
						{
							std::memcpy(sb - APPOINT_MYDATA_GAUGE_BEFORE_SCORES, detail->ghost_gauge.data(), GHOST_GAUGE_BYTES);
							*reinterpret_cast<std::int32_t*>(sb - APPOINT_MYDATA_GAUGE_LEN_BEFORE_SCORES) = GHOST_GAUGE_SAMPLES;
						}
						*reinterpret_cast<std::uint64_t*>(sb - APPOINT_MYDATA_OPT1_BEFORE_SCORES) = detail->option1;
						*reinterpret_cast<std::uint64_t*>(sb - APPOINT_MYDATA_OPT2_BEFORE_SCORES) = detail->option2;
						*reinterpret_cast<std::uint8_t*>(sb - APPOINT_MYDATA_OPT_VALID_BEFORE_SCORES) = 1;

						if (detail->has_qpro)
						{
							auto* const q = reinterpret_cast<std::int32_t*>(sb - APPOINT_TOP_QPRO_BEFORE_SCORES);
							for (int i = 0; i < 6; ++i)
								q[i] = detail->qpro[i];
							*reinterpret_cast<std::uint8_t*>(sb - APPOINT_TOP_QPRO_VALID_BEFORE_SCORES) = 1;
						}
					}
				}
			}

			// Status 3 matches native status 14 ("no remote target"): MyBest ghost is still read
			// and network-only targets cleanly fall back to the secondary pacemaker without stalling.
			std::atomic_thread_fence(std::memory_order_release);
			*reinterpret_cast<std::uint8_t*>(sb - APPOINT_STATUS_BEFORE_SCORES) = 3;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_GSTATUS1_BEFORE_SCORES) = 3;
			*reinterpret_cast<std::int32_t*>(sb - APPOINT_GSTATUS2_BEFORE_SCORES) = 3;
		}

		auto populate_local_shop_ranking(
			const int side,
			const std::int32_t mid,
			const int diff,
			const std::string& my_iidx_id) -> void
		{
			reset_shop_ranking_state(side);
			auto* const sb = scores_base_for_side(side);
			if (sb == nullptr || storage_db == nullptr || mid < 0 || diff < 0 || diff >= static_cast<int>(DIFF_COUNT))
			{
				mark_nosave_done(side);
				return;
			}

			auto const rows = database::load_local_chart_ranking(
				storage_db, stock_double_battle_scope(), mid, diff, static_cast<int>(MAX_SHOP_RANK_ENTRIES));
			auto* const entries = reinterpret_cast<shop_rank_entry_t*>(sb - RANKLIST_ENTRIES_BEFORE_SCORES);

			std::int32_t my_rank = -1;
			std::size_t count = 0;
			for (auto const& r : rows)
			{
				if (count >= MAX_SHOP_RANK_ENTRIES)
					break;

				auto& e = entries[count];
				e.rnum = static_cast<std::int32_t>(count + 1);
				auto const id_len = std::min(r.iidx_id.size(), sizeof(e.iidx_id) - 1);
				if (id_len > 0)
					std::memcpy(e.iidx_id, r.iidx_id.data(), id_len);
				auto const name_len = std::min(r.dj_name.size(), sizeof(e.name) - 1);
				if (name_len > 0)
					std::memcpy(e.name, r.dj_name.data(), name_len);
				e.score = r.ex_score;
				e.clflg = std::clamp(r.clear_flg, 0, 7);
				e.pid = r.pid;
				e.sgrade = r.sgrade;
				e.dgrade = r.dgrade;
				e.head = r.qpro[0];
				e.hair = r.qpro[1];
				e.face = r.qpro[2];
				e.hand = r.qpro[3];
				e.body = r.qpro[4];
				e.back = r.qpro[5];
				e.my_flg = (!my_iidx_id.empty() && r.iidx_id == my_iidx_id) ? 1 : 0;
				if (e.my_flg != 0)
					my_rank = e.rnum;
				e.valid = 1;
				++count;
			}

			*reinterpret_cast<std::int32_t*>(sb - RANKLIST_TOTAL_USER_BEFORE_SCORES) =
				static_cast<std::int32_t>(count);
			*reinterpret_cast<std::uint8_t*>(sb - RANKLIST_META_VALID_BEFORE_SCORES) = 1;
			*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_PREV_RANK_BEFORE_SCORES) = -1;
			*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_RANK_BEFORE_SCORES) = my_rank;
			*reinterpret_cast<std::uint8_t*>(sb - SHOPDATA_VALID_BEFORE_SCORES) = (my_rank > 0) ? 1 : 0;

			mark_nosave_done(side);
		}

		auto is_double_battle_enabled() -> bool
		{
			return bm2dx::state != nullptr &&
				   bm2dx::state->play_style == static_cast<int>(bm2dx::play_style::DP) &&
				   is_native_battle_enabled();
		}

		auto should_use_nosave_for_play() -> bool
		{
			return hooks_installed &&
				   chart_set::active.empty() &&
				   enabled &&
				   is_double_battle_enabled();
		}

		auto should_show_nosave_on_mselect() -> bool
		{
			return chart_set::switch_enabled && should_use_nosave_for_play();
		}

		auto resolve_getrank_side(const std::uintptr_t task_payload, const std::uint32_t style) -> int
		{
			if (task_payload == 0 || style >= STYLE_COUNT)
				return -1;

			auto const* const dest_scores =
				*reinterpret_cast<bm2dx::game_score_t* const*>(task_payload + 8u * style + 32u);
			auto const entries_per_player = 2u * bm2dx::max_entries();

			for (int side = 0; side < static_cast<int>(PLAYER_COUNT); ++side)
			{
				auto const* const base = bm2dx::scores[side];
				if (base != nullptr && dest_scores >= base && dest_scores < base + entries_per_player)
					return side;
			}

			return -1;
		}

		auto getrank_resp_hook_fn(void* task, void* resp_node) -> bool
		{
			auto const result = getrank_resp_hook.call<bool>(task, resp_node);

			if (task == nullptr || resp_node == nullptr || !resolve_avs_exports())
				return result;

			auto* const ctx = avs_get_ctx(resp_node);
			if (ctx == nullptr)
				return result;

			std::uint32_t style = 0;
			if (auto* const style_node = avs_find_child(ctx, resp_node, "style"))
			{
				auto const read_attr = reinterpret_cast<xrpc_read_attr_fn>(bm2dx::addr->XRPC_READ_ATTR_FN);
				if (read_attr(ctx, style_node, 0, "type@", &style) != 0 || style >= STYLE_COUNT)
					style = 0;
			}

			auto const task_payload = *reinterpret_cast<const std::uintptr_t*>(
				static_cast<const std::uint8_t*>(task) + 112);
			auto const side = resolve_getrank_side(task_payload, style);
			if (side < 0)
				return result;

			auto const max_id = static_cast<std::int64_t>(bm2dx::max_entries());
			auto const read_str_attr = (bm2dx::addr && bm2dx::addr->XRPC_READ_STR_ATTR_FN != nullptr)
				? reinterpret_cast<xrpc_read_str_attr_fn>(bm2dx::addr->XRPC_READ_STR_ATTR_FN)
				: nullptr;
			std::size_t player_entries = 0;
			std::size_t rival_entries = 0;
			std::size_t top_entries = 0;

			{
				std::scoped_lock lock { data_mutex };

				server_player_ns[side][style].clear();
				for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
					server_rival_ns[side][style][r].clear();
				server_top_ns[side][style].clear();

				for (auto* node = avs_find_child(ctx, resp_node, "m_ns");
					 node != nullptr;
					 node = avs_next_node(node, 7))
				{
					std::int32_t vals[17] {};
					if (avs_read_data(node, 6, vals, sizeof(vals)) < 0)
						continue;

					auto const rno = vals[0];
					auto const mid = vals[1];
					if (mid < 0 || static_cast<std::int64_t>(mid) >= max_id)
						continue;

					bool has_any_play = false;
					for (std::size_t d = 0; d < DIFF_COUNT; ++d)
					{
						if (vals[2 + d] > 0 || vals[7 + d] > 0 || vals[12 + d] >= 0)
						{
							has_any_play = true;
							break;
						}
					}
					if (!has_any_play)
						continue;

					if (rno == -1)
					{
						auto& entry = server_player_ns[side][style][mid];
						for (std::size_t d = 0; d < DIFF_COUNT; ++d)
						{
							entry.clear[d] = static_cast<std::int8_t>(vals[2 + d]);
							entry.score[d] = vals[7 + d];
							entry.miss[d] = vals[12 + d];
						}
						entry.is_populated = 1;
						++player_entries;
					}
					else if (rno >= 0 && rno < bm2dx::MAX_RIVALS)
					{
						auto& entry = server_rival_ns[side][style][rno][mid];
						for (std::size_t d = 0; d < DIFF_COUNT; ++d)
						{
							entry.clear[d] = static_cast<std::int8_t>(vals[2 + d]);
							entry.score[d] = vals[7 + d];
							entry.miss[d] = vals[12 + d];
						}
						entry.is_populated = 1;
						++rival_entries;
					}
				}

				static constexpr std::array<const char*, DIFF_COUNT> TOP_NAME_ATTRS = {
					"name0@", "name1@", "name2@", "name3@", "name4@",
				};

				for (auto* node = avs_find_child(ctx, resp_node, "top_ns");
					 node != nullptr;
					 node = avs_next_node(node, 7))
				{
					auto* const detail = avs_find_child(ctx, node, "detail");
					if (detail == nullptr)
						continue;

					std::int32_t vals[11] {};
					if (avs_read_data(detail, 6, vals, sizeof(vals)) < 0)
						continue;

					auto const mid = vals[0];
					if (mid < 0 || static_cast<std::int64_t>(mid) >= max_id)
						continue;

					auto& entry = server_top_ns[side][style][mid];
					for (std::size_t d = 0; d < DIFF_COUNT; ++d)
					{
						entry.clear[d] = static_cast<std::int8_t>(vals[1 + d]);
						entry.score[d] = vals[6 + d];
						entry.name[d].fill('\0');
						if (read_str_attr != nullptr)
							read_str_attr(ctx, node, TOP_NAME_ATTRS[d], entry.name[d].data(), static_cast<int>(entry.name[d].size()));
						entry.name[d].back() = '\0';
					}
					entry.populated = true;
					++top_entries;
				}

				if (player_entries > 0 || rival_entries > 0 || top_entries > 0)
					server_ns_supported.store(true, std::memory_order_release);

				if (style == 1 && player_entries > 0)
					migrate_server_side_to_local_locked(side);

				if (is_local_storage())
				{
					auto const local_count = load_local_side_locked(side);
					load_local_crates_locked();
					log::debug("[NoSave] Loaded {} local SQLite DOUBLE BATTLE score(s) for P{}", local_count, side + 1);
				}
				else
				{
					player_ns[side][style] = server_player_ns[side][style];
					for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
						rival_ns[side][style][r] = server_rival_ns[side][style][r];
					top_ns[side][style] = server_top_ns[side][style];
				}
			}

			log::debug("[NoSave] Parsed music.getrank (P{}, style={}): {} player, {} rival m_ns, {} top_ns entries",
				side + 1, style, player_entries, rival_entries, top_entries);

			return result;
		}

		auto resolve_getranksub_side(const std::uintptr_t task_payload, const std::uint32_t style) -> int
		{
			if (task_payload == 0 || style >= STYLE_COUNT || !bm2dx::addr || bm2dx::addr->PLAYER_BLOCK == nullptr)
				return -1;

			auto const dest = *reinterpret_cast<const std::uintptr_t*>(task_payload + 48u * style + 184u);
			auto const stride = static_cast<std::uintptr_t>(bm2dx::addr->SCORES_P2 - bm2dx::addr->SCORES_P1);

			for (int side = 0; side < static_cast<int>(PLAYER_COUNT); ++side)
			{
				auto const base = reinterpret_cast<std::uintptr_t>(bm2dx::addr->PLAYER_BLOCK) +
								  static_cast<std::size_t>(side) * stride;
				if (dest >= base && dest < base + stride)
					return side;
			}

			return -1;
		}

		auto getranksub_resp_hook_fn(void* task, void* resp_node) -> bool
		{
			auto const result = getranksub_resp_hook.call<bool>(task, resp_node);

			if (task == nullptr || resp_node == nullptr || !resolve_avs_exports())
				return result;

			auto* const ctx = avs_get_ctx(resp_node);
			if (ctx == nullptr)
				return result;

			std::uint32_t style = 0;
			if (auto* const style_node = avs_find_child(ctx, resp_node, "style"))
			{
				auto const read_attr = reinterpret_cast<xrpc_read_attr_fn>(bm2dx::addr->XRPC_READ_ATTR_FN);
				if (read_attr(ctx, style_node, 0, "type@", &style) != 0 || style >= STYLE_COUNT)
					style = 0;
			}

			auto const task_payload = *reinterpret_cast<const std::uintptr_t*>(
				static_cast<const std::uint8_t*>(task) + 112);
			auto const side = resolve_getranksub_side(task_payload, style);
			if (side < 0)
				return result;

			auto const max_id = static_cast<std::int64_t>(bm2dx::max_entries());
			std::size_t sub_entries = 0;

			{
				std::scoped_lock lock { data_mutex };

				for (int slot = 0; slot < bm2dx::MAX_RIVALS; ++slot)
					server_sub_rival_ns[side][style][slot].clear();

				for (auto* node = avs_find_child(ctx, resp_node, "m_ns");
					 node != nullptr;
					 node = avs_next_node(node, 7))
				{
					std::int32_t vals[7] {};
					if (avs_read_data(node, 6, vals, sizeof(vals)) < 0)
						continue;

					auto const slot = vals[0];
					auto const rival_id = vals[1];
					auto const mid = vals[2];
					auto const raw_diff = vals[3];
					auto const clflg = vals[4];
					auto const exscore = vals[5];

					if (slot < 0 || slot >= bm2dx::MAX_RIVALS || rival_id < 0 || rival_id >= 10 ||
						mid < 0 || static_cast<std::int64_t>(mid) >= max_id || raw_diff < 0)
					{
						continue;
					}

					auto const diff = static_cast<std::size_t>(raw_diff % 5);
					auto& entry = server_sub_rival_ns[side][style][slot][mid];
					entry.rival_id[diff] = rival_id;
					entry.clear[diff] = static_cast<std::int8_t>(clflg);
					entry.score[diff] = exscore;
					entry.has_diff[diff] = true;
					entry.populated = true;
					++sub_entries;
				}

				if (sub_entries > 0)
					server_ns_supported.store(true, std::memory_order_release);

				if (!is_local_storage())
				{
					for (int slot = 0; slot < bm2dx::MAX_RIVALS; ++slot)
						sub_rival_ns[side][style][slot] = server_sub_rival_ns[side][style][slot];
				}
			}

			log::debug("[NoSave] Parsed music.getranksub (P{}, style={}): {} m_ns entries",
				side + 1, style, sub_entries);

			return result;
		}

		auto crate_resp_hook_fn(void* task, void* resp_node) -> bool
		{
			auto const result = crate_resp_hook.call<bool>(task, resp_node);

			if (resp_node == nullptr || !resolve_avs_exports())
				return result;

			auto* const ctx = avs_get_ctx(resp_node);
			if (ctx == nullptr)
				return result;

			auto const read_attr = reinterpret_cast<xrpc_read_attr_fn>(bm2dx::addr->XRPC_READ_ATTR_FN);
			std::size_t c_count = 0;
			std::size_t h_count = 0;

			{
				std::scoped_lock lock { data_mutex };

				for (auto* node = avs_find_child(ctx, resp_node, "c_ns");
					 node != nullptr;
					 node = avs_next_node(node, 7))
				{
					std::int32_t mid = -1;
					if (read_attr(ctx, node, 0, "mid@", &mid) != 0 || mid <= 0)
						continue;

					std::int32_t vals[20] {};
					if (avs_read_data(node, 6, vals, sizeof(vals)) < 0)
						continue;

					auto& entry = server_crate_ns[mid];
					for (std::size_t i = 0; i < CRATE_DIFF_COUNT; ++i)
					{
						entry.clear[i] = vals[i];
						entry.fc[i] = vals[CRATE_DIFF_COUNT + i];
					}
					++c_count;
				}

				for (auto* node = avs_find_child(ctx, resp_node, "h_ns");
					 node != nullptr;
					 node = avs_next_node(node, 7))
				{
					std::int32_t mid = -1;
					if (read_attr(ctx, node, 0, "mid@", &mid) != 0 || mid <= 0)
						continue;

					std::int32_t vals[20] {};
					if (avs_read_data(node, 6, vals, sizeof(vals)) < 0)
						continue;

					auto& entry = server_crate_ns[mid];
					for (std::size_t i = 0; i < CRATE_DIFF_COUNT; ++i)
					{
						entry.hard[i] = vals[i];
						entry.exh[i] = vals[CRATE_DIFF_COUNT + i];
					}
					++h_count;
				}

				if (c_count > 0 || h_count > 0)
					server_ns_supported.store(true, std::memory_order_release);

				if (is_local_storage())
					load_local_crates_locked();
				else
					crate_ns = server_crate_ns;
			}

			if (c_count > 0 || h_count > 0)
				log::debug("[NoSave] Parsed music.crate: {} c_ns, {} h_ns entries", c_count, h_count);

			return result;
		}

		auto is_play_invalidated_by_2dxtra(const std::uint32_t side) -> bool
		{
			if (chart_load_hook::was_last_score_custom())
				return true;

			return (side == 0 && score_invalidator_hook::is_play_invalid_p1) ||
				   (side == 1 && score_invalidator_hook::is_play_invalid_p2);
		}

		auto queue_nosave_hook_fn(std::uint32_t side, std::int32_t mid, std::int32_t clid, std::int32_t is_battle) -> std::int64_t
		{
			auto const invalidated = is_play_invalidated_by_2dxtra(side);
			if (side < PLAYER_COUNT)
				pending_nosave_invalidated[side].store(invalidated, std::memory_order_release);

			if (invalidated)
			{
				if (side < PLAYER_COUNT)
				{
					last_nosave_side.store(static_cast<int>(side), std::memory_order_release);
					pending_nosave_waiting[side].store(false, std::memory_order_release);
				}

				log::debug("[NoSave] Skipping _ns cache update and flagging iidxtra_nosave=1 (P{}, mid={}, clid={}, is_battle={})",
					side + 1, mid, clid, is_battle);
				return queue_nosave_hook.call<std::int64_t>(side, mid, clid, is_battle);
			}

			if (!enabled || is_battle == 0)
				return queue_nosave_hook.call<std::int64_t>(side, mid, clid, is_battle);

			auto* const sb = scores_base_for_side(static_cast<int>(side));
			auto* const play_log = (sb != nullptr)
				? reinterpret_cast<nosave_play_log_t*>(sb - PLAY_LOG_BEFORE_SCORES)
				: nullptr;

			// Match music.reg behavior: if the player failed/quit early or used ASSIST (GET_RESULT_MISS_FN < 0),
			// send miss_num = -1 instead of raw BAD+POOR (which can be 0 on early quit and poison best miss count).
			if (play_log != nullptr && play_log->music_id == mid &&
				bm2dx::addr && bm2dx::addr->GET_RESULT_MISS_FN != nullptr)
			{
				auto const validated_miss =
					reinterpret_cast<get_result_miss_fn>(bm2dx::addr->GET_RESULT_MISS_FN)(side);
				if (validated_miss < 0)
					play_log->miss_num = -1;
			}

			auto const local_mode = is_local_storage();
			auto const can_parse_resp =
				(!local_mode && nosave_resp_hook && nosave_complete_hook && side < PLAYER_COUNT);
			if (can_parse_resp)
			{
				reset_shop_ranking_state(static_cast<int>(side));
				last_nosave_side.store(static_cast<int>(side), std::memory_order_release);
				pending_nosave_waiting[side].store(true, std::memory_order_release);
			}
			else if (local_mode && side < PLAYER_COUNT)
			{
				last_nosave_side.store(static_cast<int>(side), std::memory_order_release);
				pending_nosave_waiting[side].store(false, std::memory_order_release);
			}

			if (play_log != nullptr && mid >= 0 && clid >= 0 &&
				clid < static_cast<std::int32_t>(CRATE_DIFF_COUNT) && play_log->music_id == mid)
			{
				auto const style = static_cast<std::size_t>(clid / 5);
				auto const diff = static_cast<std::size_t>(clid % 5);
				auto const ex_score = std::max(0, play_log->ex_score);
				auto const clear_flg = std::clamp(play_log->clear_flg, 0, 7);
				auto const miss_num = play_log->miss_num;

				if (local_mode)
				{
					auto iidx_id = read_bounded_cstr(play_log->iidx_id, sizeof(play_log->iidx_id));
					if (iidx_id.empty() || iidx_id == "DUMMY")
						iidx_id = read_player_id(static_cast<int>(side));

					if (play_log->is_use_card != 0 && !iidx_id.empty() && iidx_id != "DUMMY" && storage_db != nullptr)
					{
						auto const scope = stock_double_battle_scope();
						auto const profile = read_player_profile(static_cast<int>(side), iidx_id);
						database::upsert_local_player(storage_db, profile);

						database::local_score_row row;
						row.iidx_id = profile.iidx_id;
						row.dj_name = profile.dj_name;
						row.chart_hash = scope.chart_hash;
						row.chart_set = scope.chart_set;
						row.play_style = scope.play_style;
						row.is_battle = scope.is_battle;
						row.pid = profile.pid;
						row.sgrade = profile.sgrade;
						row.dgrade = profile.dgrade;
						for (int i = 0; i < 6; ++i)
							row.qpro[i] = profile.qpro[i];
						row.has_qpro = profile.has_qpro;
						row.music_id = mid;
						row.diff = static_cast<int>(diff);
						row.ex_score = ex_score;
						row.clear_flg = clear_flg;
						row.miss_num = miss_num;
						row.option1 = play_log->option1;
						row.option2 = play_log->option2;
						row.ghost.assign(play_log->ghost, play_log->ghost + GHOST_BYTES);
						row.ghost_gauge.assign(play_log->ghost_gauge, play_log->ghost_gauge + GHOST_GAUGE_BYTES);

						if (database::upsert_local_score(storage_db, row))
						{
							log::debug("[NoSave] Saved local SQLite DOUBLE BATTLE score (P{}, id={}, mid={}, diff={}, ex={}, lamp={}, miss={})",
								side + 1, iidx_id, mid, diff, ex_score, clear_flg, miss_num);
						}
					}

					{
						std::scoped_lock lock { data_mutex };

						auto& map = player_ns[side][style];
						auto it = map.find(mid);
						if (it == map.end())
						{
							bm2dx::game_score_t fresh {};
							for (std::size_t d = 0; d < DIFF_COUNT; ++d)
								fresh.miss[d] = -1;
							fresh.score[diff] = ex_score;
							fresh.miss[diff] = miss_num;
							fresh.clear[diff] = static_cast<std::int8_t>(clear_flg);
							fresh.is_populated = 1;
							map.emplace(mid, fresh);
						}
						else
						{
							auto& entry = it->second;
							if (ex_score > entry.score[diff])
								entry.score[diff] = ex_score;

							if (miss_num >= 0)
								entry.miss[diff] = (entry.miss[diff] < 0) ? miss_num : std::min(entry.miss[diff], miss_num);

							if (clear_flg > entry.clear[diff])
								entry.clear[diff] = static_cast<std::int8_t>(clear_flg);

							entry.is_populated = 1;
						}

						load_local_tops_for_side_locked(static_cast<int>(side));
						load_local_crates_locked();
					}

					populate_local_shop_ranking(static_cast<int>(side), mid, static_cast<int>(diff), iidx_id);
					reg_dispatch_queued_db.store(true, std::memory_order_release);
				}
				else
				{
					std::scoped_lock lock { data_mutex };

					auto update_map = [&](auto& map)
					{
						auto it = map.find(mid);
						if (it == map.end())
						{
							bm2dx::game_score_t fresh {};
							for (std::size_t d = 0; d < DIFF_COUNT; ++d)
								fresh.miss[d] = -1;
							fresh.score[diff] = ex_score;
							fresh.miss[diff] = miss_num;
							fresh.clear[diff] = static_cast<std::int8_t>(clear_flg);
							fresh.is_populated = 1;
							map.emplace(mid, fresh);
						}
						else
						{
							auto& entry = it->second;
							if (ex_score > entry.score[diff])
								entry.score[diff] = ex_score;

							if (miss_num >= 0)
								entry.miss[diff] = (entry.miss[diff] < 0) ? miss_num : std::min(entry.miss[diff], miss_num);

							if (clear_flg > entry.clear[diff])
								entry.clear[diff] = static_cast<std::int8_t>(clear_flg);

							entry.is_populated = 1;
						}
					};

					update_map(server_player_ns[side][style]);
					update_map(player_ns[side][style]);

					log::debug("[NoSave] Updated cached _ns score (P{}, mid={}, clid={}, ex={}, lamp={}, miss={})",
						side + 1, mid, clid, ex_score, clear_flg, miss_num);
				}
			}

			auto const result = queue_nosave_hook.call<std::int64_t>(side, mid, clid, is_battle);

			if (can_parse_resp)
			{
				if (result == 0)
					reg_dispatch_queued_db.store(true, std::memory_order_release);
				else
					mark_nosave_done(static_cast<int>(side));
			}

			return result;
		}

		auto nosave_req_hook_fn(void* task, void* req_node) -> bool
		{
			auto const result = nosave_req_hook.call<bool>(task, req_node);

			if (task == nullptr || req_node == nullptr || !resolve_avs_exports() ||
				!bm2dx::addr || bm2dx::addr->XRPC_WRITE_INT_ATTR_FN == nullptr)
			{
				return result;
			}

			auto const task_payload = *reinterpret_cast<const std::uintptr_t*>(
				static_cast<const std::uint8_t*>(task) + 112);
			auto const side = resolve_nosave_side(task_payload);
			if (side < 0 || side >= static_cast<int>(PLAYER_COUNT))
				return result;

			if (!pending_nosave_invalidated[side].exchange(false, std::memory_order_acq_rel))
				return result;

			if (auto* const writer_ctx = avs_get_ctx(req_node))
			{
				auto const write_int_attr =
					reinterpret_cast<xrpc_write_int_attr_fn>(bm2dx::addr->XRPC_WRITE_INT_ATTR_FN);
				write_int_attr(writer_ctx, req_node, "iidxtra_nosave@", 1u);
				log::debug("[NoSave] Marked music.nosave with iidxtra_nosave=1 (P{})", side + 1);
			}

			return result;
		}

		auto nosave_resp_hook_fn(void* task, void* resp_node) -> bool
		{
			auto const result = nosave_resp_hook.call<bool>(task, resp_node);

			if (!enabled || is_local_storage() || task == nullptr || resp_node == nullptr || !resolve_avs_exports() ||
				!bm2dx::addr || bm2dx::addr->XRPC_READ_ATTR_FN == nullptr)
			{
				return result;
			}

			auto const task_payload = *reinterpret_cast<const std::uintptr_t*>(
				static_cast<const std::uint8_t*>(task) + 112);
			if (task_payload == 0)
				return result;

			auto const is_battle = *reinterpret_cast<const std::int32_t*>(task_payload + 24);
			if (is_battle == 0)
				return result;

			auto const side = resolve_nosave_side(task_payload);
			if (side < 0 || side >= static_cast<int>(PLAYER_COUNT) ||
				!pending_nosave_waiting[side].load(std::memory_order_acquire))
			{
				return result;
			}
			auto* const ctx = avs_get_ctx(resp_node);
			if (ctx == nullptr)
			{
				mark_nosave_done(side);
				return result;
			}

			auto const read_attr = reinterpret_cast<xrpc_read_attr_fn>(bm2dx::addr->XRPC_READ_ATTR_FN);
			auto const read_str_attr = bm2dx::addr->XRPC_READ_STR_ATTR_FN
				? reinterpret_cast<xrpc_read_str_attr_fn>(bm2dx::addr->XRPC_READ_STR_ATTR_FN)
				: nullptr;

			// 1. Update in-memory _ns clear/FC/HC/EXH rates from root @attr (same attributes as music.reg).
			std::int32_t mid = *reinterpret_cast<const std::int32_t*>(task_payload + 16);
			std::int32_t clid = *reinterpret_cast<const std::int32_t*>(task_payload + 20);
			std::int32_t crate = -1;
			std::int32_t frate = -1;
			std::int32_t hrate = -1;
			std::int32_t exhrate = -1;
			read_attr(ctx, resp_node, 0, "mid@", &mid);
			read_attr(ctx, resp_node, 0, "clid@", &clid);
			read_attr(ctx, resp_node, 0, "crate@", &crate);
			read_attr(ctx, resp_node, 0, "frate@", &frate);
			read_attr(ctx, resp_node, 0, "hrate@", &hrate);
			read_attr(ctx, resp_node, 0, "exhrate@", &exhrate);

			if (mid > 0 && clid >= 0 && clid < static_cast<std::int32_t>(CRATE_DIFF_COUNT) &&
				(crate >= 0 || frate >= 0 || hrate >= 0 || exhrate >= 0))
			{
				server_ns_supported.store(true, std::memory_order_release);
				std::scoped_lock lock { data_mutex };
				auto apply_crate = [&](auto& map)
				{
					auto& c = map[mid];
					if (crate >= 0 && crate <= 1000)
						c.clear[clid] = crate;
					if (frate >= 0 && frate <= 1000)
						c.fc[clid] = frate;
					if (hrate >= 0 && hrate <= 1000)
						c.hard[clid] = hrate;
					if (exhrate >= 0 && exhrate <= 1000)
						c.exh[clid] = exhrate;
				};
				apply_crate(server_crate_ns);
				apply_crate(crate_ns);
			}

			// 2. Populate Result-screen shop ranking (<ranklist> and <shopdata>) into PLAYER_BLOCK.
			if (auto* const sb = scores_base_for_side(side))
			{
				std::size_t rank_count = 0;
				if (auto* const ranklist = avs_find_child(ctx, resp_node, "ranklist"))
				{
					std::int32_t total_user_num = 0;
					read_attr(ctx, ranklist, 0, "total_user_num@", &total_user_num);
					*reinterpret_cast<std::int32_t*>(sb - RANKLIST_TOTAL_USER_BEFORE_SCORES) = total_user_num;
					*reinterpret_cast<std::uint8_t*>(sb - RANKLIST_META_VALID_BEFORE_SCORES) = 1;

					auto* const entries = reinterpret_cast<shop_rank_entry_t*>(sb - RANKLIST_ENTRIES_BEFORE_SCORES);
					std::memset(entries, 0, MAX_SHOP_RANK_ENTRIES * sizeof(shop_rank_entry_t));
					for (std::size_t i = 0; i < MAX_SHOP_RANK_ENTRIES; ++i)
						entries[i].rnum = -1;

					for (auto* data_node = avs_find_child(ctx, ranklist, "data");
						 data_node != nullptr && rank_count < MAX_SHOP_RANK_ENTRIES;
						 data_node = avs_next_node(data_node, 7))
					{
						auto& e = entries[rank_count];
						if (read_str_attr != nullptr)
						{
							read_str_attr(ctx, data_node, "iidx_id@", e.iidx_id, sizeof(e.iidx_id));
							read_str_attr(ctx, data_node, "name@", e.name, sizeof(e.name));
							read_str_attr(ctx, data_node, "opname@", e.opname, sizeof(e.opname));
						}
						read_attr(ctx, data_node, 0, "rnum@", &e.rnum);
						read_attr(ctx, data_node, 0, "score@", &e.score);
						read_attr(ctx, data_node, 0, "clflg@", &e.clflg);
						read_attr(ctx, data_node, 0, "pid@", &e.pid);
						read_attr(ctx, data_node, 0, "sgrade@", &e.sgrade);
						read_attr(ctx, data_node, 0, "dgrade@", &e.dgrade);
						read_attr(ctx, data_node, 0, "achieve@", &e.achieve);
						read_attr(ctx, data_node, 0, "head@", &e.head);
						read_attr(ctx, data_node, 0, "hair@", &e.hair);
						read_attr(ctx, data_node, 0, "face@", &e.face);
						read_attr(ctx, data_node, 0, "hand@", &e.hand);
						read_attr(ctx, data_node, 0, "body@", &e.body);
						if (read_attr(ctx, data_node, 0, "back@", &e.back) != 0)
							e.back = 0;

						std::int32_t my_flg = 0;
						read_attr(ctx, data_node, 0, "myFlg@", &my_flg);
						e.my_flg = static_cast<std::uint8_t>(my_flg != 0 ? 1 : 0);
						e.valid = 1;
						++rank_count;
					}

					// Sort ascending by rnum, with rnum == -1 sorted last.
					std::sort(entries, entries + MAX_SHOP_RANK_ENTRIES,
						[](const shop_rank_entry_t& a, const shop_rank_entry_t& b)
						{
							if (a.rnum == -1)
								return false;
							if (b.rnum == -1)
								return true;
							return a.rnum < b.rnum;
						});

					// Keep in-memory store top cache in sync with rank #1 mid-credit.
					if (rank_count > 0 && entries[0].valid && entries[0].rnum == 1 && entries[0].score > 0 &&
						mid > 0 && clid >= 0 && clid < static_cast<std::int32_t>(CRATE_DIFF_COUNT))
					{
						server_ns_supported.store(true, std::memory_order_release);
						auto const style = static_cast<std::size_t>(clid / 5);
						auto const diff = static_cast<std::size_t>(clid % 5);
						std::scoped_lock lock { data_mutex };
						auto apply_top = [&](auto& map)
						{
							auto& top = map[mid];
							top.score[diff] = entries[0].score;
							top.clear[diff] = static_cast<std::int8_t>(std::max(entries[0].clflg, 1));
							top.name[diff].fill('\0');
							std::memcpy(top.name[diff].data(), entries[0].name, sizeof(entries[0].name));
							top.name[diff].back() = '\0';
							top.populated = true;
						};
						apply_top(server_top_ns[side][style]);
						apply_top(top_ns[side][style]);
					}
				}

				if (auto* const shopdata = avs_find_child(ctx, resp_node, "shopdata"))
				{
					std::int32_t rank = -1;
					if (read_attr(ctx, shopdata, 0, "rank@", &rank) == 0)
					{
						*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_PREV_RANK_BEFORE_SCORES) = -1;
						*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_RANK_BEFORE_SCORES) = rank;
						*reinterpret_cast<std::uint8_t*>(sb - SHOPDATA_VALID_BEFORE_SCORES) = 1;
					}
					else
					{
						*reinterpret_cast<std::int32_t*>(sb - SHOPDATA_RANK_BEFORE_SCORES) = -1;
					}
				}

				log::debug("[NoSave] Parsed music.nosave response (P{}, mid={}, clid={}, crate={}, frate={}, hrate={}, exhrate={}, ranklist={})",
					side + 1, mid, clid, crate, frate, hrate, exhrate, rank_count);
			}

			mark_nosave_done(side);
			return result;
		}

		auto nosave_complete_hook_fn(void* entry) -> void*
		{
			// Fallback so Result screen never stalls if music.nosave fails or skips NOSAVE_RESP_FN.
			if (entry != nullptr)
			{
				auto const* const bytes = static_cast<const std::uint8_t*>(entry);
				auto const is_battle = *reinterpret_cast<const std::int32_t*>(bytes + 32);
				if (is_battle != 0)
				{
					auto const side = resolve_nosave_side(reinterpret_cast<std::uintptr_t>(bytes + 8));
					if (side >= 0 && side < static_cast<int>(PLAYER_COUNT) &&
						pending_nosave_waiting[side].load(std::memory_order_acquire))
					{
						mark_nosave_done(side);
					}
				}
			}

			return nosave_complete_hook.call<void*>(entry);
		}

		auto get_player_score_hook_fn(
			int side,
			std::uint32_t style,
			int mid,
			int diff,
			std::int32_t* out_exscore,
			std::int32_t* out_miss,
			std::int32_t* out_lamp) -> std::int64_t
		{
			auto const ret = get_player_score_hook.call<std::int64_t>(
				side, style, mid, diff, out_exscore, out_miss, out_lamp);

			if (ret != 0 || side < 0 || side >= static_cast<int>(PLAYER_COUNT) || style >= STYLE_COUNT || diff < 0)
				return ret;

			auto use_nosave = is_active_for_player(side);
			#ifdef _MSC_VER
			if (!use_nosave && should_use_nosave_for_play() &&
				(is_result_mybest_score_return(_ReturnAddress()) || is_result_rival_score_return(_ReturnAddress())))
			{
				use_nosave = true;
			}
			#endif

			if (!use_nosave)
				return ret;

			auto const d = static_cast<std::size_t>(diff % 5);
			std::int32_t exscore = 0;
			std::int32_t miss = -1;
			std::int32_t lamp = 0;

			{
				std::scoped_lock lock { data_mutex };

				auto const& map = player_ns[side][style];
				if (auto const it = map.find(mid); it != map.end() && it->second.is_populated)
				{
					auto const& entry = it->second;
					if (entry.clear[d] >= 0 && entry.score[d] >= 0)
					{
						exscore = entry.score[d];
						miss = entry.miss[d];
						lamp = std::clamp(static_cast<int>(entry.clear[d]), 0, 7);
					}
				}
			}

			if (out_exscore != nullptr)
				*out_exscore = exscore;
			if (out_miss != nullptr)
				*out_miss = miss;
			if (out_lamp != nullptr)
				*out_lamp = lamp;

			return 0;
		}

		auto get_rival_score_hook_fn(
			int side,
			std::uint32_t style,
			std::uint32_t rno,
			int mid,
			int diff,
			std::int32_t* out_exscore,
			std::int32_t* out_lamp) -> std::int64_t
		{
			auto const ret = get_rival_score_hook.call<std::int64_t>(
				side, style, rno, mid, diff, out_exscore, out_lamp);

			if (ret != 0 || side < 0 || side >= static_cast<int>(PLAYER_COUNT) ||
				style >= STYLE_COUNT || rno >= bm2dx::MAX_RIVALS || diff < 0)
				return ret;

			auto use_nosave = is_active_for_player(side);
			#ifdef _MSC_VER
			if (!use_nosave && should_use_nosave_for_play() && is_result_rival_entry_return(_ReturnAddress()))
				use_nosave = true;
			#endif

			if (!use_nosave)
				return ret;

			auto const d = static_cast<std::size_t>(diff % 5);
			std::int32_t exscore = 0;
			std::int32_t lamp = 0;

			{
				std::scoped_lock lock { data_mutex };

				auto const& map = rival_ns[side][style][rno];
				if (auto const it = map.find(mid); it != map.end() && it->second.is_populated)
				{
					auto const& entry = it->second;
					if (entry.clear[d] >= 0 && entry.score[d] >= 0)
					{
						exscore = entry.score[d];
						lamp = std::clamp(static_cast<int>(entry.clear[d]), 0, 7);
					}
				}
			}

			if (out_exscore != nullptr)
				*out_exscore = exscore;
			if (out_lamp != nullptr)
				*out_lamp = lamp;

			return 0;
		}

		auto get_sub_rival_score_hook_fn(
			int side,
			std::uint32_t style,
			int mid,
			int diff,
			std::uint32_t slot,
			std::int32_t* out_rival_id,
			std::int32_t* out_exscore,
			std::int32_t* out_lamp) -> std::int64_t
		{
			auto const ret = get_sub_rival_score_hook.call<std::int64_t>(
				side, style, mid, diff, slot, out_rival_id, out_exscore, out_lamp);

			if (ret != 0 || side < 0 || side >= static_cast<int>(PLAYER_COUNT) ||
				style >= STYLE_COUNT || slot >= bm2dx::MAX_RIVALS || diff < 0)
				return ret;

			auto use_nosave = is_active_for_player(side);
			#ifdef _MSC_VER
			if (!use_nosave && should_use_nosave_for_play() && is_result_sub_rival_return(_ReturnAddress()))
				use_nosave = true;
			#endif

			if (!use_nosave)
				return ret;

			auto const d = static_cast<std::size_t>(diff % 5);
			std::int32_t rival_id = -1;
			std::int32_t exscore = 0;
			std::int32_t lamp = 0;

			{
				std::scoped_lock lock { data_mutex };

				auto const& map = sub_rival_ns[side][style][slot];
				if (auto const it = map.find(mid); it != map.end() && it->second.populated)
				{
					auto const& entry = it->second;
					if (entry.has_diff[d])
					{
						rival_id = entry.rival_id[d];
						if (entry.clear[d] >= 0 && entry.score[d] >= 0)
						{
							exscore = entry.score[d];
							lamp = std::clamp(static_cast<int>(entry.clear[d]), 0, 7);
						}
					}
				}
			}

			if (out_rival_id != nullptr)
				*out_rival_id = rival_id;
			if (out_exscore != nullptr)
				*out_exscore = exscore;
			if (out_lamp != nullptr)
				*out_lamp = lamp;

			return 0;
		}

		auto get_store_top_hook_fn(
			int side,
			std::uint32_t style,
			int mid,
			int diff,
			std::int32_t* out_score,
			std::int32_t* out_lamp,
			char* out_name) -> std::int64_t
		{
			auto const ret = get_store_top_hook.call<std::int64_t>(
				side, style, mid, diff, out_score, out_lamp, out_name);

			if (ret != 0 || side < 0 || side >= static_cast<int>(PLAYER_COUNT) || style >= STYLE_COUNT || diff < 0)
				return ret;

			if (!is_active_for_player(side))
				return ret;

			auto const d = static_cast<std::size_t>(diff % 5);
			std::int32_t score = 0;
			std::int32_t lamp = 0;
			std::array<char, 8> name {};

			{
				std::scoped_lock lock { data_mutex };

				auto const& map = top_ns[side][style];
				if (auto const it = map.find(mid); it != map.end() && it->second.populated)
				{
					auto const& entry = it->second;
					score = entry.score[d];
					lamp = (entry.clear[d] > 0) ? 4 : 0;
					name = entry.name[d];
				}
			}

			if (out_score != nullptr)
				*out_score = score;
			if (out_lamp != nullptr)
				*out_lamp = lamp;
			if (out_name != nullptr)
			{
				std::memcpy(out_name, name.data(), name.size());
				out_name[name.size() - 1] = '\0';
			}

			return 0;
		}

		auto mselect_store_top_hook_fn(
			void* widget,
			int side,
			int style,
			std::uint32_t mid,
			int clid,
			std::uint32_t notes) -> std::int64_t
		{
			if (is_active_for_player(side) && clid >= 0)
			{
				if (auto const it = bm2dx::music_map.find(mid);
					it != bm2dx::music_map.end() && it->second != nullptr)
				{
					auto const diff = static_cast<std::size_t>(clid % 5);
					auto const sp_notes = (&it->second->spb_note_count)[diff];
					if (sp_notes > 0)
						notes = sp_notes * 2u;
				}
			}

			return mselect_store_top_hook.call<std::int64_t>(widget, side, style, mid, clid, notes);
		}

		template <typename FieldAccessor>
		auto lookup_crate_ns(
			SafetyHookInline& original,
			int mid,
			std::uint32_t clid,
			std::uint32_t* out_rate,
			FieldAccessor&& accessor) -> std::int64_t
		{
			if (clid >= CRATE_DIFF_COUNT || !should_show_nosave_on_mselect())
				return original.call<std::int64_t>(mid, clid, out_rate);

			auto const effective_clid = (clid < 5u) ? (clid + 5u) : clid;

			std::int32_t value = -1;
			{
				std::scoped_lock lock { data_mutex };
				if (auto const it = crate_ns.find(mid); it != crate_ns.end())
					value = accessor(it->second)[effective_clid];
			}

			if (value >= 0 && value <= 1000)
			{
				if (out_rate != nullptr)
					*out_rate = static_cast<std::uint32_t>(value);
				return 1;
			}

			if (out_rate != nullptr)
				*out_rate = 0xFFFFFFFFu;
			return 0;
		}

		auto get_clear_rate_hook_fn(int mid, std::uint32_t clid, std::uint32_t* out_rate) -> std::int64_t
		{
			return lookup_crate_ns(get_clear_rate_hook, mid, clid, out_rate,
				[](const crate_entry_t& e) -> const auto& { return e.clear; });
		}

		auto get_fc_rate_hook_fn(int mid, std::uint32_t clid, std::uint32_t* out_rate) -> std::int64_t
		{
			return lookup_crate_ns(get_fc_rate_hook, mid, clid, out_rate,
				[](const crate_entry_t& e) -> const auto& { return e.fc; });
		}

		auto get_hc_rate_hook_fn(int mid, std::uint32_t clid, std::uint32_t* out_rate) -> std::int64_t
		{
			return lookup_crate_ns(get_hc_rate_hook, mid, clid, out_rate,
				[](const crate_entry_t& e) -> const auto& { return e.hard; });
		}

		auto get_exh_rate_hook_fn(int mid, std::uint32_t clid, std::uint32_t* out_rate) -> std::int64_t
		{
			return lookup_crate_ns(get_exh_rate_hook, mid, clid, out_rate,
				[](const crate_entry_t& e) -> const auto& { return e.exh; });
		}

		auto queue_appoint_hook_fn(
			std::uint32_t side,
			std::int32_t mid,
			std::int32_t clid,
			std::int32_t* types,
			char a5,
			char a6,
			char a7) -> std::int64_t
		{
			auto const is_nosave = should_use_nosave_for_play();
			if (is_nosave)
			{
				// Never send music.appoint to the server in Local DB mode or on an unsupported server,
				// because an unsupported server would ignore is_nosave="1" and return normal DP data.
				auto const local_mode = is_local_storage();
				if (local_mode || !server_ns_supported.load(std::memory_order_acquire))
				{
					pending_appoint_nosave.store(false, std::memory_order_release);
					populate_local_appoint(static_cast<int>(side), mid, clid, types, local_mode);
					log::debug("[NoSave] Prevented network music.appoint ({}) and populated local appoint state (P{}, mid={}, clid={})",
						local_mode ? "local SQLite" : "unsupported server", side + 1, mid, clid);
					return 0;
				}

				pending_appoint_nosave.store(true, std::memory_order_release);
				log::debug("[NoSave] Queueing music.appoint with is_nosave=1 (P{}, mid={}, clid={})",
					side + 1, mid, clid);
				return queue_appoint_hook.call<std::int64_t>(side, mid, clid, types, a5, a6, a7);
			}

			pending_appoint_nosave.store(false, std::memory_order_release);
			return queue_appoint_hook.call<std::int64_t>(side, mid, clid, types, a5, a6, a7);
		}

		auto appoint_req_hook_fn(void* task, void* req_node) -> char
		{
			auto const result = appoint_req_hook.call<char>(task, req_node);

			if (!pending_appoint_nosave.load(std::memory_order_acquire))
				return result;

			if (req_node == nullptr || !bm2dx::addr || bm2dx::addr->XRPC_WRITE_INT_ATTR_FN == nullptr ||
				!resolve_avs_exports())
			{
				return result;
			}

			if (auto* const writer_ctx = avs_get_ctx(req_node))
			{
				auto const write_int_attr =
					reinterpret_cast<xrpc_write_int_attr_fn>(bm2dx::addr->XRPC_WRITE_INT_ATTR_FN);
				write_int_attr(writer_ctx, req_node, "is_nosave@", 1u);
			}

			return result;
		}

		auto calc_dj_grade(const std::uint32_t ex_score, const std::uint32_t note_count) -> std::uint32_t
		{
			if (note_count == 0)
				return 7;

			auto const rank = 8 - static_cast<int>((9u * ex_score) / (2u * note_count));
			return static_cast<std::uint32_t>(std::clamp(rank, 0, 7));
		}

		auto is_dp_battle_nosave_active(const int side) -> bool
		{
			return is_active_for_player(side);
		}

		auto score_data_calc_hook_fn(
			void* panel,
			std::uint32_t side,
			std::uint32_t* out_ex,
			std::int32_t* out_miss,
			std::uint32_t* out_djpt,
			std::uint32_t* out_notes,
			std::uint32_t* out_grade,
			std::uint32_t* out_lamp,
			std::uint8_t* out_flag) -> std::uint8_t*
		{
			auto* const ret = score_data_calc_hook.call<std::uint8_t*>(
				panel, side, out_ex, out_miss, out_djpt, out_notes, out_grade, out_lamp, out_flag);

			if (!is_dp_battle_nosave_active(static_cast<int>(side)))
				return ret;

			if (out_notes != nullptr && *out_notes > 0)
			{
				// In DOUBLE BATTLE the played chart is SP on both sides, so total notes = 2 * SP note count.
				auto const db_notes = (*out_notes) * 2u;
				*out_notes = db_notes;

				auto const ex = (out_ex != nullptr) ? *out_ex : 0u;
				auto const lamp = (out_lamp != nullptr) ? *out_lamp : 0u;
				auto const grade = calc_dj_grade(ex, db_notes);

				if (out_grade != nullptr)
					*out_grade = grade;

				if (out_djpt != nullptr && bm2dx::addr && bm2dx::addr->CALC_DJPT_FN != nullptr)
				{
					*out_djpt = reinterpret_cast<calc_djpt_fn>(bm2dx::addr->CALC_DJPT_FN)(
						static_cast<int>(ex), static_cast<int>(lamp), static_cast<int>(grade));
				}
			}

			return ret;
		}

		auto mselect_grade_hook_fn(void* mgr, std::uint32_t mid, int diff, std::uint32_t side) -> std::uint32_t
		{
			auto const original_grade = mselect_grade_hook.call<std::uint32_t>(mgr, mid, diff, side);

			if (!is_dp_battle_nosave_active(static_cast<int>(side)) || diff < 0 || diff >= static_cast<int>(DIFF_COUNT))
				return original_grade;

			auto const it_music = bm2dx::music_map.find(mid);
			if (it_music == bm2dx::music_map.end() || it_music->second == nullptr)
				return original_grade;

			auto const sp_notes = (&it_music->second->spb_note_count)[diff];
			if (sp_notes == 0)
				return original_grade;

			std::int32_t ex = 0;
			{
				std::scoped_lock lock { data_mutex };
				auto const& map = player_ns[side][1];
				if (auto const it = map.find(static_cast<std::int32_t>(mid));
					it != map.end() && it->second.is_populated &&
					it->second.clear[diff] >= 0 && it->second.score[diff] > 0)
				{
					ex = it->second.score[diff];
				}
			}

			if (ex <= 0)
				return 9u;

			return calc_dj_grade(static_cast<std::uint32_t>(ex), sp_notes * 2u);
		}

		struct optional_score_t
		{
			std::int32_t value;
			std::uint8_t has_value;
			std::uint8_t pad[3];
		};
		static_assert(sizeof(optional_score_t) == 8);

		auto score_class_border_hook_fn(
			void* mgr,
			optional_score_t* out,
			std::uint32_t mid,
			int diff,
			std::uint32_t class_idx) -> optional_score_t*
		{
			auto* const ret = score_class_border_hook.call<optional_score_t*>(mgr, out, mid, diff, class_idx);

			if (out == nullptr || bm2dx::state == nullptr ||
				diff < 0 || diff >= static_cast<int>(DIFF_COUNT) || class_idx >= 3u)
			{
				return ret;
			}

			auto const active_side = bm2dx::state->p1_active ? 0 : 1;
			if (!is_dp_battle_nosave_active(active_side))
				return ret;

			auto const it_music = bm2dx::music_map.find(mid);
			if (it_music == bm2dx::music_map.end() || it_music->second == nullptr)
				return ret;

			auto const sp_notes = (&it_music->second->spb_note_count)[diff];
			if (sp_notes == 0)
				return ret;

			// Compute Gold/Silver/Bronze (AAA/AA/A) thresholds from 2 * SP note count in DOUBLE BATTLE.
			auto const db_notes = static_cast<std::uint64_t>(sp_notes) * 2u;
			out->value = static_cast<std::int32_t>((2u * db_notes * (8u - class_idx) + 8u) / 9u);
			out->has_value = 1;
			return ret;
		}

		auto rival_rank_calc_hook_fn(
			std::uint32_t* table,
			bm2dx::music_entry_t* music_entry,
			int clid,
			int player_ex,
			int player_lamp) -> void
		{
			rival_rank_calc_hook.call<void>(table, music_entry, clid, player_ex, player_lamp);

			if (!should_use_nosave_for_play() || table == nullptr || music_entry == nullptr || clid < 0)
				return;

			auto const diff = static_cast<std::size_t>(clid % 5);
			auto const sp_notes = (&music_entry->spb_note_count)[diff];
			if (sp_notes == 0)
				return;

			auto const db_notes = sp_notes * 2u;
			auto* const entries_base = reinterpret_cast<std::int32_t*>(table + 2);
			for (std::size_t i = 0; i < 7; ++i)
			{
				auto* const e = entries_base + i * 12;
				if (e[6] >= 0)
					e[7] = static_cast<std::int32_t>(calc_dj_grade(static_cast<std::uint32_t>(e[6]), db_notes));
			}
		}

		auto is_battle_mode_hook_fn(void* options) -> bool
		{
			auto const native_battle = is_battle_mode_hook.call<bool>(options);
			if (!native_battle)
				return false;

			#ifdef _MSC_VER
			auto const* const ret_addr = _ReturnAddress();
			if (should_show_nosave_on_mselect() && is_battle_display_return(ret_addr))
				return false;
			if (should_use_nosave_for_play() && is_battle_pacemaker_return(ret_addr))
				return false;
			#endif

			return true;
		}
	}

	auto available() -> bool
		{ return hooks_installed; }

	auto is_server_supported() -> bool
	{
		return server_ns_supported.load(std::memory_order_acquire);
	}

	auto is_double_battle_active() -> bool
	{
		return is_double_battle_enabled();
	}

	auto is_active_for_player(const int player) -> bool
	{
		if (player < 0 || player >= static_cast<int>(PLAYER_COUNT))
			return false;

		return should_show_nosave_on_mselect();
	}

	auto allow_result_mybest(const int player, const void* ret_addr) -> bool
	{
		if (player < 0 || player >= static_cast<int>(PLAYER_COUNT))
			return false;

		if (!bm2dx::addr || bm2dx::addr->RESULT_MYBEST_INVALID_RETURN == nullptr || ret_addr == nullptr)
			return false;

		if (static_cast<const std::uint8_t*>(ret_addr) != bm2dx::addr->RESULT_MYBEST_INVALID_RETURN)
			return false;

		if (is_play_invalidated_by_2dxtra(static_cast<std::uint32_t>(player)))
			return false;

		return should_use_nosave_for_play();
	}

	auto begin_reg_dispatch() -> void
	{
		reg_dispatch_queued_db.store(false, std::memory_order_release);
	}

	auto finish_reg_dispatch(const bool reg_result) -> bool
	{
		auto const queued_db = reg_dispatch_queued_db.exchange(false, std::memory_order_acq_rel);
		return reg_result || queued_db;
	}

	auto player_score_count() -> std::size_t
	{
		std::scoped_lock lock { data_mutex };
		std::size_t total = 0;
		for (std::size_t p = 0; p < PLAYER_COUNT; ++p)
			for (std::size_t s = 0; s < STYLE_COUNT; ++s)
				total += player_ns[p][s].size();
		return total;
	}

	auto crate_count() -> std::size_t
	{
		std::scoped_lock lock { data_mutex };
		return crate_ns.size();
	}

	auto reload_storage() -> void
	{
		std::scoped_lock lock { data_mutex };
		sync_active_caches_locked();
	}

	auto clear_player_data(const std::uint32_t side) -> void
	{
		pending_appoint_nosave.store(false, std::memory_order_release);
		reg_dispatch_queued_db.store(false, std::memory_order_release);
		std::scoped_lock lock { data_mutex };
		if (side < PLAYER_COUNT)
		{
			pending_nosave_waiting[side].store(false, std::memory_order_release);
			pending_nosave_invalidated[side].store(false, std::memory_order_release);
			for (std::size_t s = 0; s < STYLE_COUNT; ++s)
			{
				player_ns[side][s].clear();
				top_ns[side][s].clear();
				server_player_ns[side][s].clear();
				server_top_ns[side][s].clear();
				for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
				{
					rival_ns[side][s][r].clear();
					sub_rival_ns[side][s][r].clear();
					server_rival_ns[side][s][r].clear();
					server_sub_rival_ns[side][s][r].clear();
				}
			}
			return;
		}

		last_nosave_side.store(-1, std::memory_order_release);
		for (std::size_t p = 0; p < PLAYER_COUNT; ++p)
		{
			pending_nosave_waiting[p].store(false, std::memory_order_release);
			pending_nosave_invalidated[p].store(false, std::memory_order_release);
			for (std::size_t s = 0; s < STYLE_COUNT; ++s)
			{
				player_ns[p][s].clear();
				top_ns[p][s].clear();
				server_player_ns[p][s].clear();
				server_top_ns[p][s].clear();
				for (int r = 0; r < bm2dx::MAX_RIVALS; ++r)
				{
					rival_ns[p][s][r].clear();
					sub_rival_ns[p][s][r].clear();
					server_rival_ns[p][s][r].clear();
					server_sub_rival_ns[p][s][r].clear();
				}
			}
		}
	}

	auto reset() -> void
	{
		enabled = false;
		storage_mode = STORAGE_LOCAL;
		reload_storage();
	}

	auto install_hook(database::db* db) -> void
	{
		storage_db = db;

		if (!bm2dx::addr)
			return;

		auto const& a = *bm2dx::addr;
		if (!a.GETRANK_RESP_FN || !a.CRATE_RESP_FN || !a.QUEUE_NOSAVE_FN || !a.XRPC_READ_ATTR_FN ||
			!a.GET_PLAYER_SCORE_FN || !a.GET_RIVAL_SCORE_FN ||
			!a.GET_CLEAR_RATE_FN || !a.GET_FC_RATE_FN || !a.GET_HC_RATE_FN || !a.GET_EXH_RATE_FN)
		{
			log::debug("[NoSave] Disabled: offsets unavailable for this game version");
			return;
		}

		getrank_resp_hook = safetyhook::create_inline(a.GETRANK_RESP_FN, getrank_resp_hook_fn);
		if (a.GETRANKSUB_RESP_FN != nullptr)
			getranksub_resp_hook = safetyhook::create_inline(a.GETRANKSUB_RESP_FN, getranksub_resp_hook_fn);
		crate_resp_hook = safetyhook::create_inline(a.CRATE_RESP_FN, crate_resp_hook_fn);
		queue_nosave_hook = safetyhook::create_inline(a.QUEUE_NOSAVE_FN, queue_nosave_hook_fn);
		if (a.NOSAVE_REQ_FN != nullptr && a.XRPC_WRITE_INT_ATTR_FN != nullptr)
			nosave_req_hook = safetyhook::create_inline(a.NOSAVE_REQ_FN, nosave_req_hook_fn);
		if (a.NOSAVE_RESP_FN != nullptr)
			nosave_resp_hook = safetyhook::create_inline(a.NOSAVE_RESP_FN, nosave_resp_hook_fn);
		if (a.NOSAVE_COMPLETE_FN != nullptr)
			nosave_complete_hook = safetyhook::create_inline(a.NOSAVE_COMPLETE_FN, nosave_complete_hook_fn);
		get_player_score_hook = safetyhook::create_inline(a.GET_PLAYER_SCORE_FN, get_player_score_hook_fn);
		get_rival_score_hook = safetyhook::create_inline(a.GET_RIVAL_SCORE_FN, get_rival_score_hook_fn);
		if (a.GET_SUB_RIVAL_SCORE_FN != nullptr)
			get_sub_rival_score_hook = safetyhook::create_inline(a.GET_SUB_RIVAL_SCORE_FN, get_sub_rival_score_hook_fn);
		if (a.GET_STORE_TOP_FN != nullptr)
			get_store_top_hook = safetyhook::create_inline(a.GET_STORE_TOP_FN, get_store_top_hook_fn);
		get_clear_rate_hook = safetyhook::create_inline(a.GET_CLEAR_RATE_FN, get_clear_rate_hook_fn);
		get_fc_rate_hook = safetyhook::create_inline(a.GET_FC_RATE_FN, get_fc_rate_hook_fn);
		get_hc_rate_hook = safetyhook::create_inline(a.GET_HC_RATE_FN, get_hc_rate_hook_fn);
		get_exh_rate_hook = safetyhook::create_inline(a.GET_EXH_RATE_FN, get_exh_rate_hook_fn);
		if (a.QUEUE_APPOINT_FN != nullptr && a.APPOINT_REQ_FN != nullptr && a.XRPC_WRITE_INT_ATTR_FN != nullptr)
		{
			queue_appoint_hook = safetyhook::create_inline(a.QUEUE_APPOINT_FN, queue_appoint_hook_fn);
			appoint_req_hook = safetyhook::create_inline(a.APPOINT_REQ_FN, appoint_req_hook_fn);
		}
		if (a.IS_BATTLE_MODE_FN != nullptr)
			is_battle_mode_hook = safetyhook::create_inline(a.IS_BATTLE_MODE_FN, is_battle_mode_hook_fn);
		if (a.RIVAL_RANK_CALC_FN != nullptr)
			rival_rank_calc_hook = safetyhook::create_inline(a.RIVAL_RANK_CALC_FN, rival_rank_calc_hook_fn);
		if (a.MSELECT_STORE_TOP_FN != nullptr)
			mselect_store_top_hook = safetyhook::create_inline(a.MSELECT_STORE_TOP_FN, mselect_store_top_hook_fn);
		if (a.SCORE_DATA_CALC_FN != nullptr)
			score_data_calc_hook = safetyhook::create_inline(a.SCORE_DATA_CALC_FN, score_data_calc_hook_fn);
		if (a.MSELECT_GRADE_FN != nullptr)
			mselect_grade_hook = safetyhook::create_inline(a.MSELECT_GRADE_FN, mselect_grade_hook_fn);
		if (a.SCORE_CLASS_BORDER_FN != nullptr)
			score_class_border_hook = safetyhook::create_inline(a.SCORE_CLASS_BORDER_FN, score_class_border_hook_fn);

		auto const appoint_configured =
			(a.QUEUE_APPOINT_FN != nullptr && a.APPOINT_REQ_FN != nullptr && a.XRPC_WRITE_INT_ATTR_FN != nullptr);

		auto const nosave_req_configured =
			(a.NOSAVE_REQ_FN != nullptr && a.XRPC_WRITE_INT_ATTR_FN != nullptr);

		if (!getrank_resp_hook ||
			(a.GETRANKSUB_RESP_FN != nullptr && !getranksub_resp_hook) ||
			!crate_resp_hook || !queue_nosave_hook ||
			(nosave_req_configured && !nosave_req_hook) ||
			(a.NOSAVE_RESP_FN != nullptr && !nosave_resp_hook) ||
			(a.NOSAVE_COMPLETE_FN != nullptr && !nosave_complete_hook) ||
			!get_player_score_hook || !get_rival_score_hook ||
			(a.GET_SUB_RIVAL_SCORE_FN != nullptr && !get_sub_rival_score_hook) ||
			(a.GET_STORE_TOP_FN != nullptr && !get_store_top_hook) ||
			!get_clear_rate_hook || !get_fc_rate_hook || !get_hc_rate_hook || !get_exh_rate_hook ||
			(appoint_configured && (!queue_appoint_hook || !appoint_req_hook)) ||
			(a.IS_BATTLE_MODE_FN != nullptr && !is_battle_mode_hook) ||
			(a.RIVAL_RANK_CALC_FN != nullptr && !rival_rank_calc_hook) ||
			(a.MSELECT_STORE_TOP_FN != nullptr && !mselect_store_top_hook) ||
			(a.SCORE_DATA_CALC_FN != nullptr && !score_data_calc_hook) ||
			(a.MSELECT_GRADE_FN != nullptr && !mselect_grade_hook) ||
			(a.SCORE_CLASS_BORDER_FN != nullptr && !score_class_border_hook))
		{
			log::print("[NoSave] Failed to install one or more hooks");
			shutdown();
			return;
		}

		hooks_installed = true;
		reload_storage();
		log::debug("[NoSave] Installed _ns score and clear-rate hooks");
	}

	auto shutdown() -> void
	{
		hooks_installed = false;
		storage_db = nullptr;
		server_ns_supported.store(false, std::memory_order_release);
		pending_appoint_nosave.store(false, std::memory_order_release);
		reg_dispatch_queued_db.store(false, std::memory_order_release);
		last_nosave_side.store(-1, std::memory_order_release);
		for (auto& w : pending_nosave_waiting)
			w.store(false, std::memory_order_release);
		for (auto& inv : pending_nosave_invalidated)
			inv.store(false, std::memory_order_release);
		getrank_resp_hook.reset();
		getranksub_resp_hook.reset();
		crate_resp_hook.reset();
		queue_nosave_hook.reset();
		nosave_req_hook.reset();
		nosave_resp_hook.reset();
		nosave_complete_hook.reset();
		queue_appoint_hook.reset();
		appoint_req_hook.reset();
		get_player_score_hook.reset();
		get_rival_score_hook.reset();
		get_sub_rival_score_hook.reset();
		get_store_top_hook.reset();
		get_clear_rate_hook.reset();
		get_fc_rate_hook.reset();
		get_hc_rate_hook.reset();
		get_exh_rate_hook.reset();
		is_battle_mode_hook.reset();
		rival_rank_calc_hook.reset();
		mselect_store_top_hook.reset();
		score_data_calc_hook.reset();
		mselect_grade_hook.reset();
		score_class_border_hook.reset();
	}
}
