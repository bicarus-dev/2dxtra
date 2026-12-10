#pragma once

#include "../game.h"

namespace iidxtra::practice
{
    using event = bm2dx::chart_event_t;
    using kind = bm2dx::chart_event_type;

    struct measure_range
    {
        int first = 1;
        int last = 4;

        auto valid() const -> bool { return first >= 1 && first <= last; }
        bool operator==(const measure_range&) const = default;
    };

    struct prior_sound { unsigned sample; double age_ms; };

    auto slice(std::vector<event>& events, measure_range range, float tick_ms,
               std::vector<prior_sound>& history) -> const char*;
}
