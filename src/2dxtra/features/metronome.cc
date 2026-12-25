#include <mutex>
#include <imgui.h>
#include <safetyhook.hpp>
#include "metronome.h"
#include "metronome_grid.h"
#include "chart_speed.h"
#include "custom_audio.h"
#include "regular_speed.h"
#include "../gui/main_window.h"
#include "../log.h"

namespace iidxtra::metronome
{
    namespace
    {
        SafetyHookMid queue_hook;
        std::mutex mutex;
        sound_list sounds;
        std::string scan_warning;
        std::string error;
        std::vector<beat> grid;
        cursor position;
        bool in_play = false;
        double preview_start = 0;
        int preview_beat = -1;

        auto selected_files() -> const sound_files*
        {
            // preview the first available pair when Off has no previous selection
            const auto it = settings.sound.empty() ? sounds.begin() : sounds.find(settings.sound);
            return it == sounds.end() ? nullptr : &it->second;
        }

        struct sound_pair
        {
            std::shared_ptr<void> click, accent;

            auto load() -> bool
            {
                const auto files = selected_files();
                if (!files)
                {
                    *this = {};
                    error = settings.sound.empty() ? "No complete metronome pairs found." :
                        "Metronome sound unavailable: " + settings.sound;
                    return false;
                }
                click = custom_audio::load_click(files->click, error);
                accent = click ? custom_audio::load_click(files->accent, error) : nullptr;
                if (!accent)
                    log::print("[Metronome] {}", error);
                return accent != nullptr;
            }

            auto play(bool downbeat) const -> void
            {
                const auto& voice = downbeat ? accent : click;
                custom_audio::play_click(voice.get(), settings.gain());
            }
        };

        sound_pair voices;

        auto reset_audio() -> void
        {
            preview_beat = -1;
            error.clear();
            voices = {};
        }

        auto update_preview() -> void
        {
            const auto& pulse = meters[settings.signature];
            if (preview_beat < 0 || preview_beat >= pulse.clicks() || !voices.accent)
                return;

            // preview at 120 BPM independently of the chart clock
            const auto current = static_cast<int>((ImGui::GetTime() - preview_start) * 2 / pulse.quarters());
            if (current < preview_beat)
                return;

            if (current < pulse.clicks())
                voices.play(current == 0);
            preview_beat = current + 1;
        }

        auto flush(SafetyHookContext&) -> void
        {
            // don't stall the game's keysound queue for the overlay
            const std::unique_lock lock(mutex, std::try_to_lock);
            // like live timing, use the play-field lifecycle: in_gameplay can be false in DP
            if (!lock || !in_play || !voices.accent)
                return;

            // wait for the song clock to start rather than the READY animation
            const auto tick = bm2dx::playback_tick();
            if (tick <= 0)
                return;

            if (grid.empty())
            {
                voices = {};
                error = "Chart has no usable metronome timing.";
                log::print("[Metronome] {}", error);
                return;
            }

            // use the same clock as the queued keysounds, including silent passages
            const auto tick_ms = reinterpret_cast<float (*)()>(bm2dx::addr->GAUGE_TICK_MS)();
            if (!std::isfinite(tick_ms) || tick_ms <= 0)
            {
                voices = {};
                error = "Playback timing unavailable.";
                log::print("[Metronome] {}", error);
                return;
            }
            const double now = tick * static_cast<double>(tick_ms);

            if (const auto beat = position.advance(grid, now))
                voices.play(beat->downbeat);
        }
    }

    auto capture_chart(std::uint8_t player, std::span<const bm2dx::chart_event_t> events) -> void
    {
        // one click track for both sides, including battle and double play
        const std::lock_guard lock(mutex);
        if (!settings.enabled || (player == 1 && bm2dx::state->p1_active))
            return;

        grid = build_grid(events, chart_speed::rate, regular_speed::enabled, settings.signature);
        position = {};
    }

    auto begin_play() -> void
    {
        const std::lock_guard lock(mutex);
        reset_audio();
        position = {};
        in_play = bm2dx::state->game_type != 9;
        if (in_play && settings.enabled && queue_hook)
            voices.load();
    }

    auto end_play() -> void
    {
        const std::lock_guard lock(mutex);
        in_play = false;
        preview_beat = -1;
        grid.clear();
        voices = {};
    }

    auto render_options() -> void
    {
        const std::lock_guard lock(mutex);
        ImGui::PushID("Metronome");
        ImGui::BeginDisabled(in_play || bm2dx::play_session->in_gameplay);
        ImGui::Text("Sound");
        ImGui::SameLine(285);
        ImGui::SetNextItemWidth(130);
        const bool missing = settings.enabled && !sounds.contains(settings.sound);
        const auto label = !settings.enabled ? "Off" : missing ? "(unavailable) " + settings.sound : settings.sound;
        if (ImGui::BeginCombo("##Sound", label.c_str()))
        {
            if (ImGui::Selectable("Off##Disabled", !settings.enabled))
            {
                settings.enabled = false;
                reset_audio();
            }
            for (const auto& [name, files] : sounds)
            {
                if (ImGui::Selectable(name.c_str(), settings.enabled && name == settings.sound))
                {
                    settings.enabled = true;
                    settings.sound = name;
                    reset_audio();
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        if (ImGui::Button("Preview"))
        {
            reset_audio();
            preview_start = ImGui::GetTime();
            if (voices.load())
                preview_beat = 0;
        }

        if (ImGui::IsItemHovered())
        {
            if (const auto files = selected_files())
                ImGui::SetTooltip("2dxtra_custom\\metronome\\%s\nAccent: %s\nPreview: one bar at 120 BPM (Auto: 4/4)",
                    files->click.c_str(), files->accent.c_str());
        }

        ImGui::Text("Time signature");
        ImGui::SameLine(285);
        ImGui::SetNextItemWidth(130);
        if (ImGui::BeginCombo("##Meter", meters[settings.signature].label))
        {
            for (int i = 0; i < std::size(meters); ++i)
            {
                if (ImGui::Selectable(meters[i].label, settings.signature == i))
                {
                    settings.signature = i;
                    reset_audio();
                }
            }
            ImGui::EndCombo();
        }
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("Auto follows chart measures and meter changes.\nFixed signatures follow BPM but repeat their own accents.");
        ImGui::EndDisabled();

        gui::main_window::volume_control("Volume", "MetronomeVolume", settings.volume, max_volume, options{}.volume);
        ImGui::PopID();
        if (!queue_hook)
            ImGui::TextWrapped("Metronome unavailable: cannot attach to the game sound queue.");
        if (!scan_warning.empty())
            ImGui::TextWrapped("%s", scan_warning.c_str());
        if (!error.empty())
            ImGui::TextWrapped("%s", error.c_str());

        update_preview();
    }

    auto install_hook() -> void
    {
        if (custom_audio::available())
        {
            const auto files = custom_audio::scan_files("metronome", scan_warning);
            sounds = discover(files, scan_warning);
            if (!scan_warning.empty())
                log::init("[Metronome] {}", scan_warning);
        }

        const auto& a = *bm2dx::addr;
        if (a.AUDIO_QUEUE_FLUSH && a.HI_SPEED_STATE && a.GAUGE_TICK_MS && custom_audio::available())
            queue_hook = safetyhook::create_mid(a.AUDIO_QUEUE_FLUSH, flush);
        if (!queue_hook)
            log::init("Metronome unavailable: cannot attach to the game sound queue.");
    }

    auto shutdown() -> void
    {
        queue_hook.reset();
        end_play();
    }
}
