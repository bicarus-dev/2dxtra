#pragma once

#include <cstddef>
#include <cstdint>

namespace iidxtra::nosave_scores
{
	extern bool enabled;

	auto available() -> bool;
	auto is_double_battle_active() -> bool;
	auto is_active_for_player(int player) -> bool;
	auto allow_result_mybest(int player, const void* ret_addr) -> bool;
	auto begin_reg_dispatch() -> void;
	auto finish_reg_dispatch(bool reg_result) -> bool;
	auto player_score_count() -> std::size_t;
	auto crate_count() -> std::size_t;

	auto clear_player_data(std::uint32_t side) -> void;
	auto reset() -> void;

	auto install_hook() -> void;
	auto shutdown() -> void;
}
