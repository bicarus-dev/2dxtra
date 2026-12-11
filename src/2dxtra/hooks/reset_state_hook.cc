#include <meta.h>
#include <MinHook.h>
#include "../log.h"
#include "../game.h"
#include "../gui/gui.h"
#include "../gui/unrandomizer_window.h"
#include "../chart_set.h"
#include "../score_set.h"
#include "../features/audio_balance.h"
#include "../features/custom_audio.h"
#include "../features/result_backgrounds.h"
#include "../features/gauge.h"
#include "../features/gauge_percent.h"
#include "../features/note_colors.h"
#include "../features/autoplay.h"
#include "../features/cn_override.h"
#include "../features/regular_speed.h"
#include "../features/chart_speed.h"
#include "../features/scratch_swap.h"
#include "../features/scratch_flip.h"
#include "../features/unrandomizer.h"
#include "../features/keysound_switch.h"
#include "../features/cn_transformer.h"
#include "../features/play_visuals.h"
#include "../features/timing_modifier.h"
#include "../features/autoretry.h"
#include "reset_state_hook.h"
#include "score_invalidator_hook.h"
#include "../features/fast_slow_display.h"
#include "../features/timing_histogram.h"
#include "../features/live_timing.h"
#include "../features/key_release.h"
#include "../features/song_end_shutter.h"
#include "../features/nosave_scores.h"

namespace iidxtra::reset_state_hook
{
	void* original_reset_state_fn = nullptr;

    auto reset_options() -> void
    {
        gui::play_lock_state = false;
        gui::unrandomizer_window::reset();

        audio_balance::reset();
        custom_audio::reset();
        result_backgrounds::reset();
        gauge::reset();
        gauge_percent::reset();
        note_colors::reset();
        autoplay::reset();
        cn_override::reset();
        regular_speed::reset();
        chart_speed::reset();
        scratch_swap::reset();
        unrandomizer::reset();
        keysound_switch::reset();
        cn_transformer::reset();
        play_visuals::reset();
        scratch_flip::reset();
        timing_modifier::reset();
        fast_slow_display::reset();
        timing_histogram::reset();
        live_timing::reset();
        autoretry::reset();
        nosave_scores::reset();
    }

	auto reset_state_hook_fn(std::uint32_t a1) -> void*
	{
        key_release::reset();
        song_end_shutter::end_play();

        timing_histogram::leave_result();
        live_timing::end_play();
        gauge::clear_session();

        // revert to default charts
        chart_set::revert();

        // mark session as valid
        score_invalidator_hook::reset_session();

		// clear scores
		score_set::custom.clear();

		score_set::clear_stock();
		nosave_scores::clear_player_data(a1);

		log::debug("Cleared score data");

        // reset configuration
        if (gui::config_event_mode)
        {
            log::debug("Configuration reset");

            reset_options();
        }

		return reinterpret_cast<void* (*) (std::uint32_t)>(original_reset_state_fn)(a1);
	}

	auto install_hook() -> void
		{ MH_CreateHook(bm2dx::addr->RESET_STATE_FN, reinterpret_cast<LPVOID>(reset_state_hook_fn), &original_reset_state_fn); }
}