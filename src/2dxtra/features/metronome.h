#pragma once

#include <map>
#include <span>
#include "../game.h"

namespace iidxtra::metronome
{
    inline constexpr int max_volume = 100;
    inline constexpr float max_gain = 4.0f;
    struct sound_files
    {
        std::string click, accent;
    };

    struct by_name
    {
        auto operator()(const std::string& a, const std::string& b) const -> bool
        {
            return _stricmp(a.c_str(), b.c_str()) < 0;
        }
    };
    using sound_list = std::map<std::string, sound_files, by_name>;

    inline auto discover(const std::vector<std::string>& files, std::string& warning) -> sound_list
    {
        // match the basename case-insensitively, retaining the actual filenames for AVS
        sound_list pairs;
        for (const auto& file : files)
        {
            auto name = file.substr(0, file.size() - 4);
            const bool accent = name.size() >= 7 && _stricmp(name.c_str() + name.size() - 7, "_accent") == 0;
            if (accent)
                name.resize(name.size() - 7);
            auto& pair = pairs[name];
            (accent ? pair.accent : pair.click) = file;
        }
        std::erase_if(pairs, [&](const auto& entry) {
            const auto& [name, pair] = entry;
            if (!name.empty() && !pair.click.empty() && !pair.accent.empty())
                return false;
            if (!warning.empty())
                warning += "\n";
            warning += "Missing metronome file: " + name + (pair.click.empty() ? ".sd9" : "_accent.sd9");
            return true;
        });
        return pairs;
    }

    struct meter
    {
        const char* label;
        int numerator;
        int denominator;

        // compound meters group eighth notes in threes
        auto group() const -> int
        {
            return denominator == 8 && numerator >= 6 && numerator % 3 == 0 ? 3 : 1;
        }
        auto clicks() const -> int { return numerator / group(); }
        auto quarters() const -> double { return 4.0 * group() / denominator; }
    };

    inline constexpr meter meters[] {
        {"Auto", 4, 4}, {"4/4", 4, 4}, {"3/4", 3, 4}, {"2/4", 2, 4},
        {"6/8", 6, 8}, {"8/4", 8, 4}
    };

    struct options
    {
        bool enabled = false;
        std::string sound;
        int signature = 0;
        int volume = 50;

        auto gain() const -> float { return max_gain * volume / max_volume; }
    };
    inline options settings;

    auto install_hook() -> void;
    auto shutdown() -> void;
    auto capture_chart(std::uint8_t player, std::span<const bm2dx::chart_event_t> events) -> void;
    auto begin_play() -> void;
    auto end_play() -> void;
    auto render_options() -> void;
}
