versions.push_back({
    .GAME_VERSION             = "2026091600-012",

    .DLL_CODE_SIZE            = 0x0b95400,
    .DLL_ENTRYPOINT           = 0x0a35bdc,
    .DLL_IMAGE_SIZE           = 0xc4ec000,

    .SOFT_REV_PATCH           = base + 0x0867ea9,
    .INPUT_POLL_FN            = base + 0x099ae40,
    .ARENA_PHASE_PATCH        = base + 0x04c1d60,
    .MUSIC_SELECT_CTOR        = base + 0x0529440,
    .DAN_SELECT_CTOR          = base + 0x07ecaa0, // CDanSelectScene scene-enter slot 16
    .SCENE_DTOR               = base + 0x08842c0,
    .STAGE_RESULT_FN          = base + 0x0846e60, // CStageResultScene scene-enter slot 16
    .RESET_STATE_FN           = base + 0x04cf820,
    .MSELECT_GENRE_C          = base + 0x0528240,
    .MSELECT_GENRE_B          = base + 0x05282d1,
    .MSELECT_GENRE_A          = base + 0x05283ad,
    .INIT_TEXT_RENDER_FN      = base + 0x05106e0,
    .BOOT_MODEL_TEXT_CALL     = base + 0x085937b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x085055c,
    .TEXT_INIT_FN             = base + 0x032e480,
    .TEXT_RENDER_FN           = base + 0x0510a60,
    .RESULT_ARTIST_FN         = base + 0x0839f19,
    .RESULT_BG_DRAW_FN        = base + 0x0839c50,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x0882ae0,
    .TEXTURE_REGISTER_FN      = base + 0x0344b60,
    .TEXTURE_UNREGISTER_FN    = base + 0x0344c30,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x0329f30,
    .LOAD_CHART_FN_B          = base + 0x0746f90,
    .PRACTICE_BGM_ENQUEUE     = base + 0x0744480,
    .PRACTICE_QUEUE_CALL      = base + 0x07444da,
    .PRACTICE_VOICE_STARTED   = base + 0x04a93cb,
    .PRACTICE_SYNC_POSITION   = base + 0x0743fe5,
    .PRACTICE_PLAY_COMPLETE   = base + 0x082cece,
    .PRACTICE_RETRY_DECISION  = base + 0x082da43,
    .PRACTICE_RETRY_BRANCH    = base + 0x082daca,
    .PRACTICE_LEAVE_BRANCH    = base + 0x082dad5,
    .LOAD_CHART_FN_A          = base + 0x07470b0,
    .CHART_ANALYZE_FN         = base + 0x0745e20,
    .CHART_ANALYZE_RESULT     = base + 0x0746047,
    .CHART_CALC_RADAR_FN      = base + 0x0746940,
    .GET_APP_CONFIG           = base + 0x08556e0,
    .GET_MUSIC_DATA           = base + 0x086bff0,
    .LOAD_AUDIO_FN            = base + 0x09b15a0,
    .GET_SOUND_ENTRY_FN       = base + 0x09b1140,
    .XRPC_APPLY_FN            = base + 0x09d7380,
    .REG_DISPATCH_FN          = base + 0x08341d0,
    .REG_PATCH_ADDR           = base + 0x0834f6e, // call queuing IIDX34music.reg
    .SCORE_INVALID_FN         = base + 0x074d910,
    .DAN_SAVE_FN              = base + 0x04d7e80,
    .EAAPPLI_SAVE_FN          = base + 0x04dcba0,
    .MDATA_LOAD_FN            = base + 0x084de10, // CMonitorCheckScene slot 18
    .IS_BTN_DOWN_FN_A         = base + 0x073df6d,
    .IS_BTN_DOWN_FN_B         = base + 0x073e00d,
    .AUTO_BEAM_PATCH          = base + 0x082395b,
    .AUTO_BEAM_FN             = base + 0x0823700,
    .CARD_OUT_VFUNC           = base + 0x0c776f8,
    .RENDERER_PRESENT_FN      = base + 0x08923e0,
    .APPLY_RANDOM_FN          = base + 0x0742940,
    .DARK_MODE_PATCH          = base + 0x08200db,
    .MEASURE_PATCH            = base + 0x07431a9,
    .BPM_BAR_PATCH            = base + 0x081f44a,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x073b790,
    .RETRY_CHECK_A            = base + 0x082da48,
    .RETRY_CHECK_B            = base + 0x082da5a,
    .GHOST_TARGET_FN          = base + 0x08242b9,
    .GRAPH_TARGET_FN          = base + 0x09534a5,
    .GRAPH_CONDITION          = base + 0x095345d,
    .FAIL_ANIMATION_FN        = base + 0x082e25b,
    .FAIL_PLAY_SFX_FN         = base + 0x082e28a,
    .FAIL_DURATION_JMP        = base + 0x082dc00,
    .WNDPROC_FN               = base + 0x0856c10,
    .TIMING_HOOK_FN           = base + 0x07408e0,
    .ATTRACT_SELECT_FN        = base + 0x07c0b00,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x0727850,
    .SPRITE_DRAW_FN           = base + 0x0334ed0,
    .JUDGE_APPLY_FN           = base + 0x0740260,
    .JUDGE_DISPLAY_FN         = base + 0x08279d0,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x08271a0,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x0827490,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x0827760,
    .JUDGE_PRESS_RETURN       = base + 0x0740e91,
    .JUDGE_RELEASE_RETURN     = base + 0x073fe3a,
    .CN_RELEASE_INPUT_RETURN  = base + 0x073fcc0,
    .CN_RELEASE_TIMING_RETURN = base + 0x073fd3d,
    .CN_HEAD_TIMING_RETURN    = base + 0x0740d6f,
    .CHART_NOTE_COUNT_SETUP   = base + 0x0745cd3,
    .CN_END_SPRITE_RETURN     = base + 0x082f789,
    .BSS_END_SPRITE_RETURN    = base + 0x082f5ab,
    .GET_PLAYER_OPTIONS       = base + 0x07a46f0,

    .SRAN_CANDIDATE_CHECK     = base + 0x0741ce6,
    .RESULT_OPTIONS_FN       = base + 0x07b6990,
    .RETRY_OPTIONS_FN        = base + 0x07b60e0,
    .PACEMAKER_OPTIONS_FN     = base + 0x095ca90,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x0822810,
    .RANDOM_TICKET_DATA_FN    = base + 0x07a4800,

    .SUB_MOVIE_INIT_RETURN    = base + 0x0817b37, // mode check before creating the demo movie layer
    .BGA_INIT_FN              = base + 0x08176e0, // RCX=BGA context, RDX=music, R8B=effects enabled
    .MOVIE_ENABLED_RETURN     = base + 0x082d0b8, // AL=layout video flag before the song movie loader
    .MOVIE_TEXTURE_FN         = base + 0x0982e10,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x0982fd0,
    .ELEMENT_TEXTURE_FN      = base + 0x032cbd0,
    .SUB_TITLE_CALL_RETURN    = base + 0x0822e01,
    .SUB_TITLE_DRAW_RETURN    = base + 0x0961583,
    .GET_GAME_MODE_FN         = base + 0x0862b90, // read-only; preserve instructions decoded by other plugins
    .CONCENTRATION_SHOW_FN    = base + 0x08dffa0,
    .PLAY_SCENE_DRAW_FN       = base + 0x0822bf0,
    .KEY_LIGHT_POSITION       = base + 0x0823889,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x08dfce0,
    .PLAY_LAYER_CREATE        = base + 0x032da80,
    .BGA_UPDATE_FN            = base + 0x0816d60,
    .PLAY_ELEMENT_FIND        = base + 0x032d1a0,
    .COVER_POSITION_FN        = base + 0x08297d0,
    .COVER_CONTROLLER_STRIDE  = 0x48,
    .GET_SUDDEN_POSITION      = base + 0x07b7650,

    .GAUGE_RESET              = base + 0x088f420,
    .GAUGE_DELTA_SETUP        = base + 0x088ff50,
    .GAUGE_JUDGMENT           = base + 0x088eb10,
    .GAUGE_TICK               = base + 0x08900b0,
    .GAUGE_APPLY_DELTA        = base + 0x088fdd0,
    .GAUGE_TICK_MS            = base + 0x0747980,
    .GAUGE_VALUES             = base + 0xbbbb280,
    .GAUGE_PERCENT_CALL       = base + 0x082246e,
    .ELEMENT_POSITION_FN      = base + 0x032ad10,
    .ELEMENT_SIZE_FN          = base + 0x032b3a0,
    .GAUGE_SPECIAL_STATE      = base + 0xbbb6688,
    .GAUGE_ARTWORK            = base + 0x08217b6,
    .HLS_SHADER_SOURCE        = base + 0x0d53540,
    .GAUGE_RESULT_CLEAR       = base + 0x084c6e0,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x088e390,

    .NOTE_DRAW_FN             = base + 0x07430e0,
    .NOTE_BATCHES             = base + 0x03426e0,
    .NOTE_SPRITE_CREATED      = base + 0x03359a0,
    .NOTE_BATCH_DRAW          = base + 0x034285f,

    .GAME_MODEL               = base + 0x0f42fd0,
    .GAME_STATE               = base + 0xb50b360,
    .INPUT_MANAGER            = base + 0xbbce240,
    .PLAYER_BLOCK             = base + 0x318c068,
    .SCORES_P1                = base + 0x31badd4, // player block + 0x2ed6c; 0x30-byte scores
    .SCORES_P2                = base + 0x7021b8c, // player stride 0x3e66db8
    .RIVAL_SCORES_P1          = base + 0x3b57d78, // player block + 0x9cbd10
    .RIVAL_SCORES_P2          = base + 0x79beb30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb50bfa0, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb2cab7c,
    .RANDOM_DATA              = base + 0xb025950,
    .PLAY_STATE               = base + 0xb023870,
    .PLAY_SESSION             = base + 0xb3dda30,
    .DEAD_STATE               = base + 0xb3dd5e0,
    .SUB_MOVIE_CLIP           = base + 0xb3dce60, // BGA context + 0x13c0; cleared between songs
    .PLAY_COVER_POS           = base + 0x0f40ad8,
    .PLAY_NOTE_POS            = base + 0x0f28890,
    .PLAY_BEAM_POS            = base + 0x0f3ffd0,
    .PLAY_EFFECT_POS          = base + 0x0f3f3b0,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x0f3f7c0,
    .PLAY_JUDGE_POS           = base + 0x0f40538,
    .PLAY_FS_POSITIONS        = base + 0x0f406e0, // combined, keys and scratch: three 128-byte tables
    .PLAY_RED_LINE_STATE      = base + 0xb3deee0, // four X anchors, initialization flags, then native height
    .HI_SPEED_STATE           = base + 0xb2e3b50,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x07443c3,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x074449c,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x07444df,
    .AUDIO_PLAY_FN            = base + 0x09b21d0,
    .AUDIO_PLAY_RETURN        = base + 0x04ea5a5,
    .AUDIO_GET_VOICE_FN       = base + 0x09b14c0,
    .AUDIO_MIX_GAIN           = base + 0x04aa15b,
    .AUDIO_GLOBAL_MIX         = base + 0x049d672,
    .CUSTOM_AUDIO_START       = base + 0x09b22a3,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x088d7a0,
    .CUSTOM_AUDIO_LOAD        = base + 0x09b2010,
    .CUSTOM_AUDIO_NAMES       = base + 0x0cd5330,

    .GETRANK_RESP_FN          = base + 0x09f2540,
    .GETRANKSUB_RESP_FN       = base + 0x09f32e0,
    .CRATE_RESP_FN            = base + 0x09f1f60,
    .QUEUE_NOSAVE_FN          = base + 0x04dabb0,
    .NOSAVE_REQ_FN            = base + 0x09f3de0,
    .NOSAVE_RESP_FN           = base + 0x09f3dd0,
    .NOSAVE_COMPLETE_FN       = base + 0x04bbfb0,
    .QUEUE_APPOINT_FN         = base + 0x04d9d40,
    .APPOINT_REQ_FN           = base + 0x09f1b70,
    .XRPC_READ_ATTR_FN        = base + 0x09d5f20,
    .XRPC_READ_STR_ATTR_FN    = base + 0x09d6130,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x09d5e50,
    .GET_PLAYER_SCORE_FN      = base + 0x04c7140,
    .GET_RIVAL_SCORE_FN       = base + 0x04caf80,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x04cc860,
    .GET_STORE_TOP_FN         = base + 0x04cb800,
    .GET_CLEAR_RATE_FN        = base + 0x04c36e0,
    .GET_FC_RATE_FN           = base + 0x04c5420,
    .GET_HC_RATE_FN           = base + 0x04c58b0,
    .GET_EXH_RATE_FN          = base + 0x04c4ec0,
    .IS_BATTLE_MODE_FN        = base + 0x07b77c0,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x07b2b17, // Music Select DJ level
        base + 0x07b2c22, // Music Select player score/rank summary
        base + 0x07b2de6, // Music Select player clear lamp
        base + 0x07b31e7, // Music Select rival score/rank summary
        base + 0x07b3326, // Music Select rival clear lamp
        base + 0x07b33d5, // Music Select player EX score
        base + 0x07b36b0, // Music Select target score/rank
        base + 0x072a2ee, // Music Select pacemaker rival compare
        base + 0x072a65e, // Music Select pacemaker rival availability
        base + 0x074adaf, // Music Select SCORE DATA panel visibility
        base + 0x074a03f, // Music Select score/rival subpanel visibility
        base + 0x071d018, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x095de5e, // music.appoint & pacemaker gate
        base + 0x0824002, // play-scene pacemaker graph draw
        base + 0x0824257, // play-scene target score diff display
        base + 0x096e994, // pacemaker target/ghost availability
        base + 0x083d2e8, // result-screen pacemaker target display
        base + 0x084c084, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x083da31, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x083d7c6, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x07553eb, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x075559b, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x0755645, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x0755420, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x071d040, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x074abc0, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x07b2ad0, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x07b3680, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x074c3c0, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x084c530, // Result miss count (-1 if invalid)
});
