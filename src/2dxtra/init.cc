#include <filesystem>
#include <MinHook.h>
#include "chart_set.h"
#include "score_set.h"
#include "database.h"
#include "settings.h"
#include "hooks/input_hook.h"
#include "hooks/network_hook.h"
#include "hooks/chart_load_hook.h"
#include "hooks/chart_analyze_hook.h"
#include "hooks/dan_select_hook.h"
#include "hooks/music_select_hook.h"
#include "hooks/stage_result_hook.h"
#include "hooks/mselect_genre_hook.h"
#include "hooks/mdata_load_hook.h"
#include "hooks/boot_screen_hook.h"
#include "hooks/renderer_hook.h"
#include "hooks/reset_state_hook.h"
#include "hooks/result_title_hook.h"
#include "hooks/score_invalidator_hook.h"
#include "hooks/card_out_hook.h"
#include "hooks/play_field_load_hook.h"
#include "hooks/judge_timing_hook.h"
#include "hooks/fast_slow_hook.h"
#include "hooks/attract_randomizer_hook.h"
#include "features/autoplay.h"
#include "features/long_note.h"
#include "features/audio_balance.h"
#include "features/custom_audio.h"
#include "features/result_backgrounds.h"
#include "features/gauge.h"
#include "features/gauge_percent.h"
#include "features/note_colors.h"
#include "features/key_release.h"
#include "features/unrandomizer.h"
#include "features/play_option.h"
#include "features/autoretry.h"
#include "features/practice.h"
#include "features/chart_speed.h"
#include "features/play_visuals.h"
#include "features/color_filter.h"
#include "features/scratch_flip.h"
#include "features/nosave_scores.h"

namespace iidxtra
{
	auto init(LPVOID param) -> DWORD
	{
		auto const module = static_cast<HMODULE>(param);

		MH_Initialize();

		// Open the chart database next to the module.
		wchar_t module_path[MAX_PATH] = {};
		GetModuleFileNameW(module, module_path, MAX_PATH);

		auto const cwd = std::filesystem::path { module_path }.remove_filename();
		auto const db_path = (cwd / "2dxtra.sqlite").string();
		auto const db = database::open(db_path.c_str());

		chart_set::init(db);

		// Allocate memory.
		score_set::init();

		// Initialize hooks.
		renderer_hook::install_hook();
		chart_analyze_hook::install(db);
		input_hook::install_hook();
		network_hook::install_hook();
		chart_load_hook::install_hook();
		dan_select_hook::install_hook();
		music_select_hook::install_hook();
		stage_result_hook::install_hook();
		mselect_genre_hook::install_hook();
		mdata_load_hook::install_hook();
        boot_screen_hook::install_hook();
        reset_state_hook::install_hook();
        result_title_hook::install_hook();
		score_invalidator_hook::install_hook();
        card_out_hook::install_hook();
        autoretry::install_hook();
        play_field_load_hook::install_hook();
        judge_timing_hook::install_hook();
		fast_slow_hook::install_hook();
		autoplay::install_hook();
		unrandomizer::install_hook();
		play_option::install_hook();
		attract_randomizer_hook::install_hook();
		chart_speed::install_hook();
		play_visuals::install_hook();
		scratch_flip::install_hook();
        audio_balance::install_hook();
        custom_audio::install_hook();
        result_backgrounds::install_hook();
        gauge::install_hook();
        practice::install();
        gauge_percent::install_hook();
        note_colors::install_hook();
        long_note::install_hook();
        nosave_scores::install_hook(db);

		settings::init(db);

		// Enable all hooks.
		MH_EnableHook(MH_ALL_HOOKS);

#ifndef NDEBUG
		// Wait for detach signal.
		while (true)
		{
			if (GetAsyncKeyState(VK_LSHIFT) && GetAsyncKeyState(VK_F10))
			{
                if (!result_backgrounds::shutdown())
                {
                    Sleep(250);
                    continue;
                }
				// Revert to default before unloading.
				chart_set::revert();
				break;
			}

			Sleep(10);
		}

		// Free stock score storage.
        audio_balance::shutdown();
        custom_audio::shutdown();
        practice::shutdown();
        gauge::shutdown();
        gauge_percent::shutdown();
        note_colors::shutdown();
        key_release::shutdown();
        long_note::shutdown();
        nosave_scores::shutdown();
		score_set::uninit();

		// Hooks that require extra setup.
        renderer_hook::uninstall_hook();
        color_filter::shutdown();
		card_out_hook::uninstall_hook();

		database::close(db);

		MH_Uninitialize();
		FreeLibraryAndExitThread(static_cast<HMODULE>(param), 0);
#endif

		return 0;
	}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		if (!bm2dx::resolve())
			return FALSE;

		bm2dx::set_soft_rev('E');

		CreateThread(nullptr, 0, iidxtra::init, module, 0, nullptr);
	}

	return TRUE;
}