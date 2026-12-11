#include "practice_chart.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace iidxtra::practice
{
    namespace
    {
        constexpr int padding_ms = 2000;

        auto persistent_control(kind type) -> bool
        {
            return type == kind::TEMPO || type == kind::METER || type == kind::TIMING_WINDOW ||
                type == kind::SAMPLE_P1 || type == kind::SAMPLE_P2;
        }
    }

    // Called before the native ms-to-tick conversion. Preserve the exact tick
    // distance between events, including charts not aligned to video frames.
    auto slice(std::vector<event>& events, measure_range range, float tick_ms,
               std::vector<prior_sound>& history) -> const char*
    {
        const auto end = std::find_if(events.begin(), events.end(), [](const auto& e) {
            return e.type == kind::END_OF_SONG;
        });
        if (end == events.end() || end->offset <= 0 || end->offset > 3600000 ||
            !(tick_ms >= 1 && tick_ms <= 100))
            return "Unsupported chart length or game clock.";
        std::vector<int> bars;
        for (auto it = events.begin(); it != end; ++it)
            if (it->type == kind::MEASURE_BAR && it->offset < end->offset &&
                (bars.empty() || bars.back() != it->offset))
                bars.push_back(it->offset);
        if (!range.valid() || static_cast<size_t>(range.last) > bars.size())
            return "The selected measures are outside this chart.";
        const int start = bars[range.first - 1];
        const int stop = static_cast<size_t>(range.last) == bars.size() ? end->offset : bars[range.last];
        const auto tick = [tick_ms](int ms) { return static_cast<int>(ms / tick_ms + 0.4f); };
        const int origin = tick(std::max(0, start - padding_ms));
        const auto shift = [&](int ms) {
            const int target = tick(ms) - origin;
            if (target <= 0) return 0;
            const int shifted = static_cast<int>(std::lround(ms - origin * double(tick_ms)));
            return tick(shifted) == target ? shifted : static_cast<int>(std::lround(target * double(tick_ms)));
        };
        std::vector<event> out;
        std::vector<prior_sound> prior;
        std::array<int, 2> counts {};
        out.reserve(events.size());
        const auto marker = [&] {
            // Sample 1 is also the game's BGM sync reference. Dispatch the
            // reconstructed voices instead of playing this marker from zero.
            if (!prior.empty())
            {
                const bool has_reference = std::ranges::any_of(prior, [](auto s) { return s.sample == 1; });
                out.push_back({0, kind::BGM, 0, static_cast<std::int16_t>(has_reference ? 1 : prior.front().sample)});
            }
        };
        bool inserted = false;
        for (auto it = events.begin(); it != end; ++it)
        {
            auto e = *it;
            if (e.offset < 0 || e.offset > end->offset)
                return "Invalid chart timestamp.";
            const int t = tick(e.offset);
            if (!inserted && t >= origin)
            {
                marker();
                inserted = true;
            }
            if (e.offset >= stop + padding_ms) continue;
            const unsigned type = static_cast<unsigned>(e.type);
            if (type <= 1 || type == 100 || type == 101)
            {
                const int tail = e.offset + static_cast<std::uint16_t>(e.value);
                if (e.value && e.offset < start && tail >= start)
                    return "A charge note crosses the start measure; pick an earlier first measure.";
                if (e.value && e.offset >= start && e.offset < stop && tail >= stop)
                    return "A charge note continues past your last measure. Choose a later last measure.";
                if (e.offset < start || e.offset >= stop) continue;
                // The raw NOTE_COUNT counts heads; native analysis adds CN tails.
                ++counts[type % 2];
            }
            if (t < origin)
            {
                if (e.type == kind::BGM)
                {
                    prior.push_back({static_cast<std::uint16_t>(e.value), (origin - t) * double(tick_ms)});
                    continue;
                }
                if (e.type == kind::MEASURE_BAR) continue;
            }
            // Native tempo setup keeps only the first change at a timestamp.
            // Collapse earlier controls to their last value at the cut.
            if (origin && t <= origin && persistent_control(e.type))
                std::erase_if(out, [&](const event& old) {
                    return old.type == e.type && (e.type == kind::TEMPO || e.type == kind::METER ||
                        old.parameter == e.parameter);
                });
            e.offset = shift(e.offset);
            out.push_back(e);
        }
        if (!inserted) marker();
        for (auto& e : out)
            if (e.type == kind::NOTE_COUNT && (e.parameter == 0 || e.parameter == 1))
                e.value = static_cast<std::int16_t>(counts[e.parameter]);
        const int finish = shift(stop + padding_ms);
        for (auto it = end; it != events.end() && it->type == kind::END_OF_SONG; ++it)
            out.push_back({finish, it->type, it->parameter, it->value});
        out.push_back({std::numeric_limits<int>::max(), kind::NOTE_P1, 0, 0});
        if (out.size() > bm2dx::CHART_EVENT_CAPACITY)
            return "Practice chart exceeds the native buffer.";
        events.swap(out);
        history.swap(prior);
        return nullptr;
    }
}
