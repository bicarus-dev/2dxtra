#pragma once

#include <cstddef>
#include <cstdint>

namespace database { struct db; }

namespace iidxtra::nosave_scores
{
	inline constexpr int STORAGE_LOCAL = 0;
	inline constexpr int STORAGE_SERVER = 1;

	extern bool enabled;
	extern int storage_mode;

	auto available() -> bool;
	auto is_server_supported() -> bool;
	auto is_double_battle_active() -> bool;
	auto is_active_for_player(int player) -> bool;
	auto allow_result_mybest(int player, const void* ret_addr) -> bool;
	auto begin_reg_dispatch() -> void;
	auto finish_reg_dispatch(bool reg_result) -> bool;
	auto player_score_count() -> std::size_t;
	auto crate_count() -> std::size_t;
	auto reload_storage() -> void;

	auto clear_player_data(std::uint32_t side) -> void;
	auto reset() -> void;

	auto install_hook(database::db* db) -> void;
	auto shutdown() -> void;
}
