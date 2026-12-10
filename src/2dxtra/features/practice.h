#pragma once

#include "../game.h"
#include "gauge_types.h"

namespace iidxtra::practice
{
    struct gauge_setup
    {
        gauge::native_gauge base = gauge::native_gauge::Normal;
        int percent = 22;
        bool dan = false;
    };
    auto starting_gauge() -> std::optional<gauge_setup>;
    auto reject(const char* reason) -> void;
    auto chart(std::uint8_t player, std::vector<bm2dx::chart_event_t>& events) -> void;
    auto render() -> void;
    auto window_open() -> bool;
    auto render_modifier() -> void;
    auto end_session() -> void;
    auto install() -> void;
    auto shutdown() -> void;
}
