#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <cmath>
#include <mutex>
#include <utility>
#include <imgui.h>
#include <safetyhook.hpp>
#include "practice.h"
#include "practice_chart.h"
#include "chart_speed.h"
#include "gauge.h"
#include "../chart_set.h"
#include "../hooks/score_invalidator_hook.h"
#include "../log.h"

namespace iidxtra::practice
{
    namespace
    {
        SafetyHookInline bgm;
        std::array<SafetyHookMid, 5> hooks;
        enum class phase { idle, armed, playing, stopping };
        std::atomic state {phase::idle};
        std::atomic_bool installed, visible, repeat;
        bool focus_requested = false;
        std::mutex mutex;
        measure_range draft, next_range;
        struct gauge_choice { const char* name; gauge::native_gauge base; bool dan = false; };
        constexpr gauge_choice gauges[] = {
            {"Normal", gauge::native_gauge::Normal}, {"Easy", gauge::native_gauge::Easy},
            {"Hard", gauge::native_gauge::Hard}, {"EX Hard", gauge::native_gauge::ExHard},
            {"DAN", gauge::native_gauge::Hard, true}
        };
        int gauge_index = 0, start_percent = 22;
        std::string error_message;
        std::vector<prior_sound> history;
        std::atomic_bool pending_audio;
        std::atomic_int sync_age;
        struct seek { void* voice; int frame; };
        thread_local std::array<seek, 100> slots {};
        thread_local seek next {};

        auto in_run(phase current) -> bool
        {
            return current == phase::playing || current == phase::stopping;
        }

        auto reset_session() -> void
        {
            state = phase::idle;
            pending_audio = false;
            history.clear();
            sync_age = 0;
        }

        auto unavailable_reason() -> const char*
        {
            const auto* s = bm2dx::state;
            if (!s || (s->game_type != 1 && s->game_type != 2 && s->game_type != 5 && s->game_type != 6))
                return "Choose Free, Standard, Step Up or Premium Free.";
            if ((s->p1_active != 0) == (s->p2_active != 0))
                return "Practice requires one active player.";
            if (!gauge::available()) return "Gauge controls are unavailable.";
            if (!gauge::custom_available()) return "Disable 2dx-gsm to use practice.";
            return nullptr;
        }

        struct queue_t
        {
            int keys[32];
            bool enabled;
            unsigned samples[100];
            int count;
        };
        static_assert(offsetof(queue_t, count) == 532);

        auto enqueue(queue_t* queue, unsigned sample) -> void
        {
            if (!queue->enabled || !pending_audio.exchange(false))
                return bgm.call<void>(queue, sample);

            // The first BGM record is our tick-zero marker. Native song
            // voices retrigger per sample, and groups 0..254 choke each other.
            std::vector<prior_sound> prior;
            {
                const std::lock_guard lock(mutex);
                prior.swap(history);
            }
            if (!in_run(state)) return bgm.call<void>(queue, sample);
            slots = {};
            std::bitset<8192> samples;
            std::bitset<255> groups;
            struct layer { unsigned sample; seek position; int age; };
            std::vector<layer> layers;
            for (auto it = prior.rbegin(); it != prior.rend(); ++it)
            {
                if (!it->sample || it->sample >= samples.size() || samples.test(it->sample))
                    continue;
                samples.set(it->sample);
                const auto voice = chart_speed::describe_song_voice(it->sample);
                if (!voice) continue; // An unpopulated slot is silent in native playback too.
                if (voice->group < groups.size())
                {
                    if (groups.test(voice->group)) continue;
                    groups.set(voice->group);
                }
                const auto frame = static_cast<std::uint64_t>(voice->rate * it->age_ms / 1000.0);
                if (frame < voice->frames && frame <= INT_MAX)
                    layers.push_back({it->sample, {voice->voice, static_cast<int>(frame)},
                        static_cast<int>(std::lround(it->age_ms))});
            }
            if (queue->count < 0 || queue->count > 100 ||
                layers.size() > static_cast<size_t>(100 - queue->count))
                return reject("Cannot restore the backing audio in the game sound queue.");
            for (auto it = layers.rbegin(); it != layers.rend(); ++it)
            {
                slots[queue->count] = it->position;
                if (it->sample == 1) sync_age = it->age;
                bgm.call<void>(queue, it->sample);
            }
        }
    }

    auto reject(const char* reason) -> void
    {
        const std::lock_guard lock(mutex);
        if (state == phase::idle || state == phase::stopping) return;
        log::print("[Practice] {}", reason);
        error_message = reason;
        state = phase::stopping;
        visible = true;
    }

    auto starting_gauge() -> std::optional<gauge_setup>
    {
        const std::lock_guard lock(mutex);
        if (state == phase::idle || state == phase::stopping || unavailable_reason()) return {};
        const auto& choice = gauges[gauge_index];
        return gauge_setup {choice.base, start_percent, choice.dan};
    }

    auto chart(std::uint8_t player, std::vector<event>& events) -> void
    {
        if (state == phase::idle) return;
        measure_range range;
        {
            const std::lock_guard lock(mutex);
            if (state == phase::idle) return;
            if (state == phase::stopping)
            {
                // A new chart can load without going through select or results.
                reset_session();
                return;
            }
            score_invalidator_hook::invalidate(player);
            state = phase::playing;
            range = next_range;
        }
        pending_audio = false;
        sync_age = 0;
        if (const auto reason = unavailable_reason()) return reject(reason);
        const auto ms = reinterpret_cast<float(*)()>(bm2dx::addr->GAUGE_TICK_MS)();
        std::vector<prior_sound> prior;
        if (const auto reason = slice(events, range, ms, prior)) return reject(reason);
        {
            const std::lock_guard lock(mutex);
            history = std::move(prior);
            pending_audio = !history.empty();
        }
    }

    auto end_session() -> void
    {
        const std::lock_guard lock(mutex);
        reset_session();
    }

    auto window_open() -> bool { return visible.load(); }

    static auto request_exit() -> void
    {
        state = in_run(state) ? phase::stopping : phase::idle;
    }

    auto render_modifier() -> void
    {
        if (!installed) return;
        ImGui::TextUnformatted("Practice");
        ImGui::SameLine(285);
        if (ImGui::Button("Open Practice"))
        {
            visible = true;
            focus_requested = true;
        }
    }

    auto render() -> void
    {
        if (!visible) return;
        if (std::exchange(focus_requested, false))
        {
            ImGui::SetNextWindowCollapsed(false);
            ImGui::SetNextWindowFocus();
        }
        bool open = true;
        if (ImGui::Begin("IIDX Practice", state == phase::idle ? &open : nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            const std::lock_guard lock(mutex);
            const auto current = state.load();
            ImGui::InputInt("First measure", &draft.first, 1, 100, ImGuiInputTextFlags_ParseEmptyRefVal);
            ImGui::InputInt("Last measure", &draft.last, 1, 100, ImGuiInputTextFlags_ParseEmptyRefVal);
            if (!draft.valid())
                ImGui::TextDisabled("%s", draft.first < 1 ? "First measure must be at least 1." :
                    "Last measure must not be before the first.");
            if (current != phase::idle)
            {
                ImGui::Text("Next run: %d to %d", next_range.first, next_range.last);
                ImGui::SameLine();
                ImGui::BeginDisabled(!draft.valid() || next_range == draft || current == phase::stopping);
                if (ImGui::Button("Apply range")) next_range = draft;
                ImGui::EndDisabled();
            }
            ImGui::Separator();
            ImGui::Combo("Gauge", &gauge_index, [](void*, int i) { return gauges[i].name; },
                nullptr, static_cast<int>(std::size(gauges)));
            ImGui::SliderInt("Starting gauge", &start_percent, 2, 100, "%d%%", ImGuiSliderFlags_AlwaysClamp);
            bool loop = repeat;
            if (ImGui::Checkbox("Repeat", &loop)) repeat = loop;
            ImGui::Separator();
            if (current != phase::idle)
            {
                if (current == phase::armed) ImGui::TextUnformatted("Select a chart to begin.");
                if (current == phase::playing) ImGui::TextDisabled("Gauge changes apply next run.");
                if (current == phase::stopping) ImGui::TextUnformatted("Ending run...");
                ImGui::BeginDisabled(current == phase::stopping);
                if (ImGui::Button(current == phase::armed ? "Cancel" : "Exit practice")) request_exit();
                ImGui::EndDisabled();
            }
            else
            {
                const auto reason = chart_set::switch_enabled ? unavailable_reason() : "Return to music select to start.";
                ImGui::BeginDisabled(reason || !draft.valid());
                if (ImGui::Button("Practice next chart"))
                {
                    next_range = draft;
                    error_message.clear();
                    state = phase::armed;
                }
                ImGui::EndDisabled();
                if (reason) ImGui::TextDisabled("%s", reason);
            }
            if (!error_message.empty()) ImGui::TextWrapped("%s", error_message.c_str());
        }
        ImGui::End();
        if (!open) visible = false;
    }

    auto shutdown() -> void
    {
        installed = visible = false;
        for (auto& hook : hooks) hook.reset();
        bgm.reset();
        end_session();
    }

    auto install() -> void
    {
        const auto& a = *bm2dx::addr;
        if (!a.PRACTICE_BGM_ENQUEUE || !a.PRACTICE_QUEUE_CALL || !a.PRACTICE_VOICE_STARTED ||
            !a.PRACTICE_SYNC_POSITION || !a.PRACTICE_PLAY_COMPLETE || !a.PRACTICE_RETRY_DECISION ||
            !a.PRACTICE_RETRY_BRANCH || !a.PRACTICE_LEAVE_BRANCH)
        {
            log::print("[Practice] Missing offsets for this build; practice disabled.");
            return;
        }
        bgm = safetyhook::create_inline(a.PRACTICE_BGM_ENQUEUE, enqueue);
        hooks[0] = safetyhook::create_mid(a.PRACTICE_QUEUE_CALL, [](SafetyHookContext& c) {
            if (!in_run(state) || c.rbx >= slots.size()) return;
            next = std::exchange(slots[c.rbx], seek{});
            if (c.rcx == 1 && !next.voice) sync_age = 0;
        });
        hooks[1] = safetyhook::create_mid(a.PRACTICE_VOICE_STARTED, [](SafetyHookContext& c) {
            // Inside VoiceImpl::Play's lock, after the default frame-zero
            // assignment but before publication to the mixer.
            if (next.voice && reinterpret_cast<void*>(c.rbx) == next.voice && in_run(state))
            {
                *reinterpret_cast<int*>(c.rbx + 0x88) = next.frame;
                next = {};
            }
        });
        hooks[2] = safetyhook::create_mid(a.PRACTICE_SYNC_POSITION, [](SafetyHookContext& c) {
            if (in_run(state) && sync_age) c.rax = std::max(0, static_cast<int>(c.rax) - sync_age);
        });
        hooks[3] = safetyhook::create_mid(a.PRACTICE_PLAY_COMPLETE, [](SafetyHookContext& c) {
            if (state == phase::stopping) c.rax = 1;
        });
        hooks[4] = safetyhook::create_mid(a.PRACTICE_RETRY_DECISION, [](SafetyHookContext& c) {
            // This state runs after native end-of-attempt cleanup and its
            // short transition delay. Use the same entry as manual quick retry.
            const auto current = state.load();
            if (!in_run(current)) return;
            if (repeat && current == phase::playing)
                c.rip = reinterpret_cast<std::uintptr_t>(bm2dx::addr->PRACTICE_RETRY_BRANCH);
            else
            {
                c.rip = reinterpret_cast<std::uintptr_t>(bm2dx::addr->PRACTICE_LEAVE_BRANCH);
                end_session();
            }
        });
        if (!bgm || std::ranges::any_of(hooks, [](const auto& h) { return !h; }))
        {
            shutdown();
            log::print("[Practice] Could not install all target-build hooks; practice disabled.");
            return;
        }
        installed = true;
    }
}
