versions.push_back({
    .GAME_VERSION             = "2026102700-012",

    .DLL_CODE_SIZE            = 0x0b6ba00,
    .DLL_ENTRYPOINT           = 0x0a12dfc,
    .DLL_IMAGE_SIZE           = 0xc490000,

    .SOFT_REV_PATCH           = base + 0x0853789,
    .INPUT_POLL_FN            = base + 0x0976cc0,
    .ARENA_PHASE_PATCH        = base + 0x04aebd0,
    .MUSIC_SELECT_CTOR        = base + 0x0515510,
    .DAN_SELECT_CTOR          = base + 0x07d1d30,
    .SCENE_DTOR               = base + 0x086fee0,
    .STAGE_RESULT_FN          = base + 0x08327f0,
    .RESET_STATE_FN           = base + 0x04bc6e0,
    .MSELECT_GENRE_C          = base + 0x0514310,
    .MSELECT_GENRE_B          = base + 0x05143a1,
    .MSELECT_GENRE_A          = base + 0x051447d,
    .INIT_TEXT_RENDER_FN      = base + 0x04fd4d0,
    .BOOT_MODEL_TEXT_CALL     = base + 0x0844c5b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x083be3c,
    .TEXT_INIT_FN             = base + 0x031b2e0,
    .TEXT_RENDER_FN           = base + 0x04fe460,
    .RESULT_ARTIST_FN         = base + 0x0825aa9,
    .RESULT_BG_DRAW_FN        = base + 0x08257e0,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x086e700,
    .TEXTURE_REGISTER_FN      = base + 0x03319c0,
    .TEXTURE_UNREGISTER_FN    = base + 0x0331a90,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x0316d90,
    .LOAD_CHART_FN_B          = base + 0x072b180,
    .PRACTICE_BGM_ENQUEUE     = base + 0x0728670,
    .PRACTICE_QUEUE_CALL      = base + 0x07286ca,
    .PRACTICE_VOICE_STARTED   = base + 0x049622b,
    .PRACTICE_SYNC_POSITION   = base + 0x07281d5,
    .PRACTICE_PLAY_COMPLETE   = base + 0x081895e,
    .PRACTICE_RETRY_DECISION  = base + 0x08194d3,
    .PRACTICE_RETRY_BRANCH    = base + 0x081955a,
    .PRACTICE_LEAVE_BRANCH    = base + 0x0819565,
    .LOAD_CHART_FN_A          = base + 0x072b2a0,
    .CHART_ANALYZE_FN         = base + 0x072a010,
    .CHART_ANALYZE_RESULT     = base + 0x072a237,
    .CHART_CALC_RADAR_FN      = base + 0x072ab30,
    .GET_APP_CONFIG           = base + 0x0840fc0,
    .GET_MUSIC_DATA           = base + 0x0857c10,
    .LOAD_AUDIO_FN            = base + 0x098d420,
    .GET_SOUND_ENTRY_FN       = base + 0x098cfc0,
    .XRPC_APPLY_FN            = base + 0x09b3530,
    .REG_DISPATCH_FN          = base + 0x081fd60,
    .REG_PATCH_ADDR           = base + 0x0820afe,
    .SCORE_INVALID_FN         = base + 0x0731b10,
    .DAN_SAVE_FN              = base + 0x04c4c80,
    .EAAPPLI_SAVE_FN          = base + 0x04c9950,
    .MDATA_LOAD_FN            = base + 0x08396f0,
    .IS_BTN_DOWN_FN_A         = base + 0x072215d,
    .IS_BTN_DOWN_FN_B         = base + 0x07221fd,
    .AUTO_BEAM_PATCH          = base + 0x080f49b,
    .AUTO_BEAM_FN             = base + 0x080f240,
    .CARD_OUT_VFUNC           = base + 0x0c4d408,
    .RENDERER_PRESENT_FN      = base + 0x087dd40,
    .APPLY_RANDOM_FN          = base + 0x0726b30,
    .DARK_MODE_PATCH          = base + 0x080bc38,
    .MEASURE_PATCH            = base + 0x0727399,
    .BPM_BAR_PATCH            = base + 0x080afaa,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x071f980,
    .RETRY_CHECK_A            = base + 0x08194d8,
    .RETRY_CHECK_B            = base + 0x08194ea,
    .GHOST_TARGET_FN          = base + 0x080fdf9,
    .GRAPH_TARGET_FN          = base + 0x092e6a5,
    .GRAPH_CONDITION          = base + 0x092e65d,
    .FAIL_ANIMATION_FN        = base + 0x0819ceb,
    .FAIL_PLAY_SFX_FN         = base + 0x0819d1a,
    .FAIL_DURATION_JMP        = base + 0x0819690,
    .WNDPROC_FN               = base + 0x08424f0,
    .TIMING_HOOK_FN           = base + 0x0724ad0,
    .ATTRACT_SELECT_FN        = base + 0x07a5d80,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x070ba40,
    .SPRITE_DRAW_FN           = base + 0x0321d30,
    .JUDGE_APPLY_FN           = base + 0x0724450,
    .JUDGE_DISPLAY_FN         = base + 0x0813510,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x0812ce0,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x0812fd0,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x08132a0,
    .JUDGE_PRESS_RETURN       = base + 0x0725081,
    .JUDGE_RELEASE_RETURN     = base + 0x072402a,
    .CN_RELEASE_INPUT_RETURN  = base + 0x0723eb0,
    .CN_RELEASE_TIMING_RETURN = base + 0x0723f2d,
    .CN_HEAD_TIMING_RETURN    = base + 0x0724f5f,
    .CHART_NOTE_COUNT_SETUP   = base + 0x0729ec3,
    .CN_END_SPRITE_RETURN     = base + 0x081b319,
    .BSS_END_SPRITE_RETURN    = base + 0x081b13b,
    .GET_PLAYER_OPTIONS       = base + 0x0789770,

    .SRAN_CANDIDATE_CHECK     = base + 0x0725ed6,
    .RESULT_OPTIONS_FN       = base + 0x079ba10,
    .RETRY_OPTIONS_FN        = base + 0x079b160,
    .PACEMAKER_OPTIONS_FN     = base + 0x0937c90,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x080e350,
    .RANDOM_TICKET_DATA_FN    = base + 0x0789880,

    .SUB_MOVIE_INIT_RETURN    = base + 0x080302e,
    .BGA_INIT_FN              = base + 0x0802e60,
    .MOVIE_ENABLED_RETURN     = base + 0x0818b48,
    .MOVIE_TEXTURE_FN         = base + 0x095ef30,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x095f0f0,
    .ELEMENT_TEXTURE_FN      = base + 0x0319a30,
    .SUB_TITLE_CALL_RETURN    = base + 0x080e941,
    .SUB_TITLE_DRAW_RETURN    = base + 0x093c783,
    .GET_GAME_MODE_FN         = base + 0x084e470,
    .CONCENTRATION_SHOW_FN    = base + 0x08cb900,
    .PLAY_SCENE_DRAW_FN       = base + 0x080e730,
    .KEY_LIGHT_POSITION       = base + 0x080f3c9,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x08cb640,
    .PLAY_LAYER_CREATE        = base + 0x031a8e0,
    .BGA_UPDATE_FN            = base + 0x0802420,
    .PLAY_ELEMENT_FIND        = base + 0x031a000,
    .COVER_POSITION_FN        = base + 0x0815350,
    .COVER_CONTROLLER_STRIDE  = 0x38,
    .GET_SUDDEN_POSITION      = base + 0x079c6d0,

    .GAUGE_RESET              = base + 0x087afd0,
    .GAUGE_DELTA_SETUP        = base + 0x087bb00,
    .GAUGE_JUDGMENT           = base + 0x087a6c0,
    .GAUGE_TICK               = base + 0x087bc60,
    .GAUGE_APPLY_DELTA        = base + 0x087b980,
    .GAUGE_TICK_MS            = base + 0x072bb70,
    .GAUGE_VALUES             = base + 0xbb61c60,
    .GAUGE_PERCENT_CALL       = base + 0x080dfae,
    .ELEMENT_POSITION_FN      = base + 0x0317b70,
    .ELEMENT_SIZE_FN          = base + 0x0318200,
    .GAUGE_SPECIAL_STATE      = base + 0xbb5d068,
    .GAUGE_ARTWORK            = base + 0x080d2f6,
    .HLS_SHADER_SOURCE        = base + 0x0d2b540,
    .GAUGE_RESULT_CLEAR       = base + 0x0837fc0,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x0879f40,

    .NOTE_DRAW_FN             = base + 0x07272d0,
    .NOTE_BATCHES             = base + 0x032f540,
    .NOTE_SPRITE_CREATED      = base + 0x0322800,
    .NOTE_BATCH_DRAW          = base + 0x032f6bf,

    .GAME_MODEL               = base + 0x0f13fb0,
    .GAME_STATE               = base + 0xb4b1d80,
    .INPUT_MANAGER            = base + 0xbb73df0,
    .PLAYER_BLOCK             = base + 0x3135e58,
    .SCORES_P1                = base + 0x31646cc, // player block + 0x2e874; 0x30-byte scores
    .SCORES_P2                = base + 0x6fcaf8c, // player stride 0x3e668c0
    .RIVAL_SCORES_P1          = base + 0x3b01670, // player block + 0x9cb818
    .RIVAL_SCORES_P2          = base + 0x7967f30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb4b29c0, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb27241c,
    .RANDOM_DATA              = base + 0xafcd1f0,
    .PLAY_STATE               = base + 0xafcb110,
    .PLAY_SESSION             = base + 0xb384980,
    .DEAD_STATE               = base + 0xb384530,
    .SUB_MOVIE_CLIP           = base + 0xb383d70,
    .PLAY_COVER_POS           = base + 0x0f11ac8,
    .PLAY_NOTE_POS            = base + 0x0ef98d0,
    .PLAY_BEAM_POS            = base + 0x0f10fc0,
    .PLAY_EFFECT_POS          = base + 0x0f10390,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x0f107a0,
    .PLAY_JUDGE_POS           = base + 0x0f11528,
    .PLAY_FS_POSITIONS        = base + 0x0f116d0,
    .PLAY_RED_LINE_STATE      = base + 0xb385e10,
    .HI_SPEED_STATE           = base + 0xb28b340,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x07285b3,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x072868c,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x07286cf,
    .AUDIO_PLAY_FN            = base + 0x098e050,
    .AUDIO_PLAY_RETURN        = base + 0x04d7375,
    .AUDIO_GET_VOICE_FN       = base + 0x098d340,
    .AUDIO_MIX_GAIN           = base + 0x0496fbb,
    .AUDIO_GLOBAL_MIX         = base + 0x048a4d2,
    .CUSTOM_AUDIO_START       = base + 0x098e123,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x0879350,
    .CUSTOM_AUDIO_LOAD        = base + 0x098de90,
    .CUSTOM_AUDIO_NAMES       = base + 0x0caaf40,

    .GETRANK_RESP_FN          = base + 0x09cf520,
    .GETRANKSUB_RESP_FN       = base + 0x09d02c0,
    .CRATE_RESP_FN            = base + 0x09cef40,
    .QUEUE_NOSAVE_FN          = base + 0x04c7920,
    .NOSAVE_REQ_FN            = base + 0x09d0dc0,
    .NOSAVE_RESP_FN           = base + 0x09d0db0,
    .NOSAVE_COMPLETE_FN       = base + 0x04a8e10,
    .QUEUE_APPOINT_FN         = base + 0x04c6ab0,
    .APPOINT_REQ_FN           = base + 0x09ceb50,
    .XRPC_READ_ATTR_FN        = base + 0x09b20d0,
    .XRPC_READ_STR_ATTR_FN    = base + 0x09b22e0,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x09b2000,
    .GET_PLAYER_SCORE_FN      = base + 0x04b3fa0,
    .GET_RIVAL_SCORE_FN       = base + 0x04b7de0,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x04b9700,
    .GET_STORE_TOP_FN         = base + 0x04b8660,
    .GET_CLEAR_RATE_FN        = base + 0x04b0680,
    .GET_FC_RATE_FN           = base + 0x04b2260,
    .GET_HC_RATE_FN           = base + 0x04b26f0,
    .GET_EXH_RATE_FN          = base + 0x04b1d00,
    .IS_BATTLE_MODE_FN        = base + 0x079c840,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x0797b97, // Music Select DJ level
        base + 0x0797ca2, // Music Select player score/rank summary
        base + 0x0797e66, // Music Select player clear lamp
        base + 0x0798267, // Music Select rival score/rank summary
        base + 0x07983a6, // Music Select rival clear lamp
        base + 0x0798455, // Music Select player EX score
        base + 0x0798730, // Music Select target score/rank
        base + 0x070e4de, // Music Select pacemaker rival compare
        base + 0x070e84e, // Music Select pacemaker rival availability
        base + 0x072efaf, // Music Select SCORE DATA panel visibility
        base + 0x072e23f, // Music Select score/rival subpanel visibility
        base + 0x0701208, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x093905e, // music.appoint & pacemaker gate
        base + 0x080fb42, // play-scene pacemaker graph draw
        base + 0x080fd97, // play-scene target score diff display
        base + 0x0949b94, // pacemaker target/ghost availability
        base + 0x0828e78, // result-screen pacemaker target display
        base + 0x0837964, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x08295c1, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x0829356, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x073977b, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x073992b, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x07399d5, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x07397b0, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x0701230, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x072edc0, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x0797b50, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x0798700, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x07305c0, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x0837e10, // Result miss count (-1 if invalid)
});
