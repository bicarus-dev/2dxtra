versions.push_back({
    .GAME_VERSION             = "2026091600-010",

    .DLL_CODE_SIZE            = 0x0c64200,
    .DLL_ENTRYPOINT           = 0x0b02b3c,
    .DLL_IMAGE_SIZE           = 0xc5ff000,

    .SOFT_REV_PATCH           = base + 0x0934fb9,
    .INPUT_POLL_FN            = base + 0x0a67d70,
    .ARENA_PHASE_PATCH        = base + 0x058f760,
    .MUSIC_SELECT_CTOR        = base + 0x05f6e40,
    .DAN_SELECT_CTOR          = base + 0x08b9cc0,
    .SCENE_DTOR               = base + 0x09513d0,
    .STAGE_RESULT_FN          = base + 0x0914080,
    .RESET_STATE_FN           = base + 0x059d220,
    .MSELECT_GENRE_C          = base + 0x05f5c40,
    .MSELECT_GENRE_B          = base + 0x05f5cd1,
    .MSELECT_GENRE_A          = base + 0x05f5dad,
    .INIT_TEXT_RENDER_FN      = base + 0x05de0e0,
    .BOOT_MODEL_TEXT_CALL     = base + 0x092648b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x091d68c,
    .TEXT_INIT_FN             = base + 0x032e480,
    .TEXT_RENDER_FN           = base + 0x05df070,
    .RESULT_ARTIST_FN         = base + 0x0907139,
    .RESULT_BG_DRAW_FN        = base + 0x0906e70,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x094fbf0,
    .TEXTURE_REGISTER_FN      = base + 0x0344b60,
    .TEXTURE_UNREGISTER_FN    = base + 0x0344c30,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x0329f30,
    .LOAD_CHART_FN_B          = base + 0x08141b0,
    .PRACTICE_BGM_ENQUEUE     = base + 0x08116a0,
    .PRACTICE_QUEUE_CALL      = base + 0x08116fa,
    .PRACTICE_VOICE_STARTED   = base + 0x04b461b,
    .PRACTICE_SYNC_POSITION   = base + 0x0811205,
    .PRACTICE_PLAY_COMPLETE   = base + 0x08fa0ee,
    .PRACTICE_RETRY_DECISION  = base + 0x08fac63,
    .PRACTICE_RETRY_BRANCH    = base + 0x08facea,
    .PRACTICE_LEAVE_BRANCH    = base + 0x08facf5,
    .LOAD_CHART_FN_A          = base + 0x08142d0,
    .CHART_ANALYZE_FN         = base + 0x0813040,
    .CHART_ANALYZE_RESULT     = base + 0x0813267,
    .CHART_CALC_RADAR_FN      = base + 0x0813b60,
    .GET_APP_CONFIG           = base + 0x0922810,
    .GET_MUSIC_DATA           = base + 0x0939100,
    .LOAD_AUDIO_FN            = base + 0x0a7e700,
    .GET_SOUND_ENTRY_FN       = base + 0x0a7e2a0,
    .XRPC_APPLY_FN            = base + 0x0aa42e0,
    .REG_DISPATCH_FN          = base + 0x09013f0,
    .REG_PATCH_ADDR           = base + 0x090218e,
    .SCORE_INVALID_FN         = base + 0x081ab30,
    .DAN_SAVE_FN              = base + 0x05a5880,
    .EAAPPLI_SAVE_FN          = base + 0x05aa5a0,
    .MDATA_LOAD_FN            = base + 0x091af40,
    .IS_BTN_DOWN_FN_A         = base + 0x080b17d,
    .IS_BTN_DOWN_FN_B         = base + 0x080b21d,
    .AUTO_BEAM_PATCH          = base + 0x08f0b7b,
    .AUTO_BEAM_FN             = base + 0x08f0920,
    .CARD_OUT_VFUNC           = base + 0x0d46608,
    .RENDERER_PRESENT_FN      = base + 0x095f4f0,
    .APPLY_RANDOM_FN          = base + 0x080fb60,
    .DARK_MODE_PATCH          = base + 0x08ed2fb,
    .MEASURE_PATCH            = base + 0x08103c9,
    .BPM_BAR_PATCH            = base + 0x08ec66a,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x0808990,
    .RETRY_CHECK_A            = base + 0x08fac68,
    .RETRY_CHECK_B            = base + 0x08fac7a,
    .GHOST_TARGET_FN          = base + 0x08f14d9,
    .GRAPH_TARGET_FN          = base + 0x0a203b5,
    .GRAPH_CONDITION          = base + 0x0a2036d,
    .FAIL_ANIMATION_FN        = base + 0x08fb47b,
    .FAIL_PLAY_SFX_FN         = base + 0x08fb4aa,
    .FAIL_DURATION_JMP        = base + 0x08fae20,
    .WNDPROC_FN               = base + 0x0923d20,
    .TIMING_HOOK_FN           = base + 0x080db00,
    .ATTRACT_SELECT_FN        = base + 0x088dd20,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x07f4a50,
    .SPRITE_DRAW_FN           = base + 0x0334ed0,
    .JUDGE_APPLY_FN           = base + 0x080d480,
    .JUDGE_DISPLAY_FN         = base + 0x08f4bf0,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x08f43c0,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x08f46b0,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x08f4980,
    .JUDGE_PRESS_RETURN       = base + 0x080e0b1,
    .JUDGE_RELEASE_RETURN     = base + 0x080d05a,
    .CN_RELEASE_INPUT_RETURN  = base + 0x080cee0,
    .CN_RELEASE_TIMING_RETURN = base + 0x080cf5d,
    .CN_HEAD_TIMING_RETURN    = base + 0x080df8f,
    .CHART_NOTE_COUNT_SETUP   = base + 0x0812ef3,
    .CN_END_SPRITE_RETURN     = base + 0x08fc9a9,
    .BSS_END_SPRITE_RETURN    = base + 0x08fc7cb,
    .GET_PLAYER_OPTIONS       = base + 0x0871910,

    .SRAN_CANDIDATE_CHECK     = base + 0x080ef06,
    .RESULT_OPTIONS_FN       = base + 0x0883bb0,
    .RETRY_OPTIONS_FN        = base + 0x0883300,
    .PACEMAKER_OPTIONS_FN     = base + 0x0a299a0,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x08efa30,
    .RANDOM_TICKET_DATA_FN    = base + 0x0871a20,

    .SUB_MOVIE_INIT_RETURN    = base + 0x08e4d57,
    .BGA_INIT_FN              = base + 0x08e4900,
    .MOVIE_ENABLED_RETURN     = base + 0x08fa2d8,
    .MOVIE_TEXTURE_FN         = base + 0x0a4fd40,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x0a4ff00,
    .ELEMENT_TEXTURE_FN      = base + 0x032cbd0,
    .SUB_TITLE_CALL_RETURN    = base + 0x08f0021,
    .SUB_TITLE_DRAW_RETURN    = base + 0x0a2e493,
    .GET_GAME_MODE_FN         = base + 0x092fca0,
    .CONCENTRATION_SHOW_FN    = base + 0x09acec0,
    .PLAY_SCENE_DRAW_FN       = base + 0x08efe10,
    .KEY_LIGHT_POSITION       = base + 0x08f0aa9,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x09acc00,
    .PLAY_LAYER_CREATE        = base + 0x032da80,
    .BGA_UPDATE_FN            = base + 0x08e3f80,
    .PLAY_ELEMENT_FIND        = base + 0x032d1a0,
    .COVER_POSITION_FN        = base + 0x08f69f0,
    .COVER_CONTROLLER_STRIDE  = 0x48,
    .GET_SUDDEN_POSITION      = base + 0x0884870,

    .GAUGE_RESET              = base + 0x095c530,
    .GAUGE_DELTA_SETUP        = base + 0x095d060,
    .GAUGE_JUDGMENT           = base + 0x095bc20,
    .GAUGE_TICK               = base + 0x095d1c0,
    .GAUGE_APPLY_DELTA        = base + 0x095cee0,
    .GAUGE_TICK_MS            = base + 0x0814ba0,
    .GAUGE_VALUES             = base + 0xbcbb2c0,
    .GAUGE_PERCENT_CALL       = base + 0x08ef68e,
    .ELEMENT_POSITION_FN      = base + 0x032ad10,
    .ELEMENT_SIZE_FN          = base + 0x032b3a0,
    .GAUGE_SPECIAL_STATE      = base + 0xbcb66c8,
    .GAUGE_ARTWORK            = base + 0x08ee9d6,
    .HLS_SHADER_SOURCE        = base + 0x0e22540,
    .GAUGE_RESULT_CLEAR       = base + 0x0919810,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x095b4a0,

    .NOTE_DRAW_FN             = base + 0x0810300,
    .NOTE_BATCHES             = base + 0x03426e0,
    .NOTE_SPRITE_CREATED      = base + 0x03359a0,
    .NOTE_BATCH_DRAW          = base + 0x034285f,

    .GAME_MODEL               = base + 0x1041fd0,
    .GAME_STATE               = base + 0xb60b3a0,
    .INPUT_MANAGER            = base + 0xbcce280,
    .PLAYER_BLOCK             = base + 0x328c068,
    .SCORES_P1                = base + 0x32badd4, // player block + 0x2ed6c; 0x30-byte scores
    .SCORES_P2                = base + 0x7121b8c, // player stride 0x3e66db8
    .RIVAL_SCORES_P1          = base + 0x3c57d78, // player block + 0x9cbd10
    .RIVAL_SCORES_P2          = base + 0x7abeb30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb60bfe0, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb3cabbc,
    .RANDOM_DATA              = base + 0xb125990,
    .PLAY_STATE               = base + 0xb123870,
    .PLAY_SESSION             = base + 0xb4dda70,
    .DEAD_STATE               = base + 0xb4dd620,
    .SUB_MOVIE_CLIP           = base + 0xb4dcea0,
    .PLAY_COVER_POS           = base + 0x103fad8,
    .PLAY_NOTE_POS            = base + 0x1027890,
    .PLAY_BEAM_POS            = base + 0x103efd0,
    .PLAY_EFFECT_POS          = base + 0x103e3b0,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x103e7c0,
    .PLAY_JUDGE_POS           = base + 0x103f538,
    .PLAY_FS_POSITIONS        = base + 0x103f6e0,
    .PLAY_RED_LINE_STATE      = base + 0xb4def20,
    .HI_SPEED_STATE           = base + 0xb3e3b90,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x08115e3,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x08116bc,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x08116ff,
    .AUDIO_PLAY_FN            = base + 0x0a7f330,
    .AUDIO_PLAY_RETURN        = base + 0x05b7fa5,
    .AUDIO_GET_VOICE_FN       = base + 0x0a7e620,
    .AUDIO_MIX_GAIN           = base + 0x04b53ab,
    .AUDIO_GLOBAL_MIX         = base + 0x04a88c2,
    .CUSTOM_AUDIO_START       = base + 0x0a7f403,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x095a8b0,
    .CUSTOM_AUDIO_LOAD        = base + 0x0a7f170,
    .CUSTOM_AUDIO_NAMES       = base + 0x0da4240,

    .GETRANK_RESP_FN          = base + 0x0abf4a0,
    .GETRANKSUB_RESP_FN       = base + 0x0ac0240,
    .CRATE_RESP_FN            = base + 0x0abeec0,
    .QUEUE_NOSAVE_FN          = base + 0x05a85b0,
    .NOSAVE_REQ_FN            = base + 0x0ac0d40,
    .NOSAVE_RESP_FN           = base + 0x0ac0d30,
    .NOSAVE_COMPLETE_FN       = base + 0x05899b0,
    .QUEUE_APPOINT_FN         = base + 0x05a7740,
    .APPOINT_REQ_FN           = base + 0x0abead0,
    .XRPC_READ_ATTR_FN        = base + 0x0aa2e80,
    .XRPC_READ_STR_ATTR_FN    = base + 0x0aa3090,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x0aa2db0,
    .GET_PLAYER_SCORE_FN      = base + 0x0594b40,
    .GET_RIVAL_SCORE_FN       = base + 0x0598980,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x059a260,
    .GET_STORE_TOP_FN         = base + 0x0599200,
    .GET_CLEAR_RATE_FN        = base + 0x05910e0,
    .GET_FC_RATE_FN           = base + 0x0592e20,
    .GET_HC_RATE_FN           = base + 0x05932b0,
    .GET_EXH_RATE_FN          = base + 0x05928c0,
    .IS_BATTLE_MODE_FN        = base + 0x08849e0,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x087fd37, // Music Select DJ level
        base + 0x087fe42, // Music Select player score/rank summary
        base + 0x0880006, // Music Select player clear lamp
        base + 0x0880407, // Music Select rival score/rank summary
        base + 0x0880546, // Music Select rival clear lamp
        base + 0x08805f5, // Music Select player EX score
        base + 0x08808d0, // Music Select target score/rank
        base + 0x07f74ee, // Music Select pacemaker rival compare
        base + 0x07f785e, // Music Select pacemaker rival availability
        base + 0x0817fcf, // Music Select SCORE DATA panel visibility
        base + 0x081725f, // Music Select score/rival subpanel visibility
        base + 0x07ea218, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x0a2ad6e, // music.appoint & pacemaker gate
        base + 0x08f1222, // play-scene pacemaker graph draw
        base + 0x08f1477, // play-scene target score diff display
        base + 0x0a3b8a4, // pacemaker target/ghost availability
        base + 0x090a508, // result-screen pacemaker target display
        base + 0x09191b4, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x090ac51, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x090a9e6, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x082260b, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x08227bb, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x0822865, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x0822640, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x07ea240, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x0817de0, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x087fcf0, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x08808a0, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x08195e0, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x0919660, // Result miss count (-1 if invalid)
});
