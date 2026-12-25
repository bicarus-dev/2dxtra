#pragma once

#include <algorithm>
#include <cmath>
#include <span>
#include "metronome.h"

namespace iidxtra::metronome
{
    struct beat
    {
        double ms;
        bool downbeat;
    };

    inline auto build_grid(std::span<const bm2dx::chart_event_t> events, float rate, bool regular, int signature)
        -> std::vector<beat>
    {
        using enum bm2dx::chart_event_type;
        if (!std::isfinite(rate) || rate <= 0 || signature < 0 || signature >= static_cast<int>(std::size(meters)))
            return {};

        // ignore unused buffer entries and any trailing DP markers past the terminator
        const auto end = std::ranges::find(events, END_OF_SONG, &bm2dx::chart_event_t::type);
        if (end == events.end())
            return {};
        events = events.first(end - events.begin() + 1);

        std::vector<beat> beats;
        auto pulse = meters[signature];
        const bool automatic = signature == 0;
        // real bar lines take precedence over counting, including unusually long measures
        const bool follow_bars = automatic && !regular && std::ranges::any_of(events, [](const auto& event) {
            return event.type == MEASURE_BAR && event.offset > 0;
        });
        std::optional<std::int32_t> last_tempo;
        double quarter = 0;
        double interval = 0;
        double next = 0;
        int count = 0;
        bool downbeat = !follow_bars;

        for (const auto& event : events)
        {
            if (event.type != TEMPO && event.type != END_OF_SONG &&
                !(automatic && (event.type == MEASURE_BAR || event.type == METER)))
                continue;

            // chart speed has already scaled the event timestamps, but not the BPM
            const double at = event.offset;
            // a beat within the final millisecond can be the rounded end marker itself
            const auto limit = event.type == END_OF_SONG ? at - 1.0 : at;
            while (interval > 0 && next < limit)
            {
                if (beats.size() >= bm2dx::MAX_PLAY_NOTES * 4)
                    return {};
                beats.push_back({next, downbeat});
                count = (count + 1) % pulse.clicks();
                downbeat = !follow_bars && count == 0;
                next += interval;
            }
            if (event.type == END_OF_SONG)
                return beats;

            // carry the unfinished fraction of the beat across timing changes
            const auto remaining = interval > 0 ? (next - at) / interval : 0;
            if (event.type == TEMPO)
            {
                // native playback uses the first tempo at each timestamp
                if (last_tempo == event.offset)
                    continue;
                last_tempo = event.offset;
                const auto divisor = static_cast<std::uint8_t>(event.parameter);
                const auto value = static_cast<std::uint16_t>(event.value);
                if (!divisor || !value)
                    return {};

                quarter = 60000.0 * divisor / (value * static_cast<double>(rate));
            }
            else if (event.type == METER)
            {
                if (event.value <= 0 || event.parameter <= 0)
                    continue;
                pulse = {nullptr, event.value, event.parameter};
            }
            if (event.type != MEASURE_BAR)
            {
                interval = quarter * pulse.quarters();
                next = at + remaining * interval;
                if (event.type == TEMPO || follow_bars)
                    continue;
            }

            if (!beats.empty() && at - beats.back().ms <= 2)
            {
                // a rounded bar can fall just after the beat it marks
                beats.back().downbeat = true;
                count = 1 % pulse.clicks();
                downbeat = !follow_bars && count == 0;
                if (!regular)
                {
                    beats.back().ms = at;
                    next = at + interval;
                }
            }
            else if (!regular || next - at <= 2)
            {
                // regular speed ignores bar lines that drift off the fixed pulse
                if (!regular)
                    next = at;
                count = 0;
                downbeat = true;
            }
        }
        return {};
    }

    struct cursor
    {
        std::size_t index = 0;
        double previous = -1;

        auto advance(std::span<const beat> beats, double now) -> const beat*
        {
            if (now < previous)
                index = std::ranges::lower_bound(beats, now, {}, &beat::ms) - beats.begin();
            previous = now;

            // consume each beat once; never replay a backlog after a stall
            const beat* latest = nullptr;
            while (index < beats.size() && beats[index].ms <= now)
                latest = &beats[index++];
            return latest && now - latest->ms <= 50 ? latest : nullptr;
        }
    };
}
