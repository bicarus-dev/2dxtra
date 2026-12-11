versions.push_back({
    .GAME_VERSION             = "2026102700-010",

    .DLL_CODE_SIZE            = 0x0c3a800,
    .DLL_ENTRYPOINT           = 0x0adfd5c,
    .DLL_IMAGE_SIZE           = 0xc5a3000,

    .SOFT_REV_PATCH           = base + 0x0920899,
    .INPUT_POLL_FN            = base + 0x0a43bf0,
    .ARENA_PHASE_PATCH        = base + 0x057c5d0,
    .MUSIC_SELECT_CTOR        = base + 0x05e2f10,
    .DAN_SELECT_CTOR          = base + 0x089ef50,
    .SCENE_DTOR               = base + 0x093cff0,
    .STAGE_RESULT_FN          = base + 0x08ff9b0,
    .RESET_STATE_FN           = base + 0x058a0e0,
    .MSELECT_GENRE_C          = base + 0x05e1d10,
    .MSELECT_GENRE_B          = base + 0x05e1da1,
    .MSELECT_GENRE_A          = base + 0x05e1e7d,
    .INIT_TEXT_RENDER_FN      = base + 0x05caed0,
    .BOOT_MODEL_TEXT_CALL     = base + 0x0911d6b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x0908f6c,
    .TEXT_INIT_FN             = base + 0x031b2e0,
    .TEXT_RENDER_FN           = base + 0x05cbe60,
    .RESULT_ARTIST_FN         = base + 0x08f2c69,
    .RESULT_BG_DRAW_FN        = base + 0x08f29a0,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x093b810,
    .TEXTURE_REGISTER_FN      = base + 0x03319c0,
    .TEXTURE_UNREGISTER_FN    = base + 0x0331a90,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x0316d90,
    .LOAD_CHART_FN_B          = base + 0x07f83a0,
    .PRACTICE_BGM_ENQUEUE     = base + 0x07f5890,
    .PRACTICE_QUEUE_CALL      = base + 0x07f58ea,
    .PRACTICE_VOICE_STARTED   = base + 0x04a147b,
    .PRACTICE_SYNC_POSITION   = base + 0x07f53f5,
    .PRACTICE_PLAY_COMPLETE   = base + 0x08e5b1e,
    .PRACTICE_RETRY_DECISION  = base + 0x08e6693,
    .PRACTICE_RETRY_BRANCH    = base + 0x08e671a,
    .PRACTICE_LEAVE_BRANCH    = base + 0x08e6725,
    .LOAD_CHART_FN_A          = base + 0x07f84c0,
    .CHART_ANALYZE_FN         = base + 0x07f7230,
    .CHART_ANALYZE_RESULT     = base + 0x07f7457,
    .CHART_CALC_RADAR_FN      = base + 0x07f7d50,
    .GET_APP_CONFIG           = base + 0x090e0f0,
    .GET_MUSIC_DATA           = base + 0x0924d20,
    .LOAD_AUDIO_FN            = base + 0x0a5a580,
    .GET_SOUND_ENTRY_FN       = base + 0x0a5a120,
    .XRPC_APPLY_FN            = base + 0x0a80490,
    .REG_DISPATCH_FN          = base + 0x08ecf20,
    .REG_PATCH_ADDR           = base + 0x08edcbe,
    .SCORE_INVALID_FN         = base + 0x07fed30,
    .DAN_SAVE_FN              = base + 0x0592680,
    .EAAPPLI_SAVE_FN          = base + 0x0597350,
    .MDATA_LOAD_FN            = base + 0x0906820,
    .IS_BTN_DOWN_FN_A         = base + 0x07ef36d,
    .IS_BTN_DOWN_FN_B         = base + 0x07ef40d,
    .AUTO_BEAM_PATCH          = base + 0x08dc65b,
    .AUTO_BEAM_FN             = base + 0x08dc400,
    .CARD_OUT_VFUNC           = base + 0x0d1c308,
    .RENDERER_PRESENT_FN      = base + 0x094ae50,
    .APPLY_RANDOM_FN          = base + 0x07f3d50,
    .DARK_MODE_PATCH          = base + 0x08d8df8,
    .MEASURE_PATCH            = base + 0x07f45b9,
    .BPM_BAR_PATCH            = base + 0x08d816a,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x07ecb80,
    .RETRY_CHECK_A            = base + 0x08e6698,
    .RETRY_CHECK_B            = base + 0x08e66aa,
    .GHOST_TARGET_FN          = base + 0x08dcfb9,
    .GRAPH_TARGET_FN          = base + 0x09fb5b5,
    .GRAPH_CONDITION          = base + 0x09fb56d,
    .FAIL_ANIMATION_FN        = base + 0x08e6eab,
    .FAIL_PLAY_SFX_FN         = base + 0x08e6eda,
    .FAIL_DURATION_JMP        = base + 0x08e6850,
    .WNDPROC_FN               = base + 0x090f600,
    .TIMING_HOOK_FN           = base + 0x07f1cf0,
    .ATTRACT_SELECT_FN        = base + 0x0872fa0,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x07d8c40,
    .SPRITE_DRAW_FN           = base + 0x0321d30,
    .JUDGE_APPLY_FN           = base + 0x07f1670,
    .JUDGE_DISPLAY_FN         = base + 0x08e06d0,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x08dfea0,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x08e0190,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x08e0460,
    .JUDGE_PRESS_RETURN       = base + 0x07f22a1,
    .JUDGE_RELEASE_RETURN     = base + 0x07f124a,
    .CN_RELEASE_INPUT_RETURN  = base + 0x07f10d0,
    .CN_RELEASE_TIMING_RETURN = base + 0x07f114d,
    .CN_HEAD_TIMING_RETURN    = base + 0x07f217f,
    .CHART_NOTE_COUNT_SETUP   = base + 0x07f70e3,
    .CN_END_SPRITE_RETURN     = base + 0x08e84d9,
    .BSS_END_SPRITE_RETURN    = base + 0x08e82fb,
    .GET_PLAYER_OPTIONS       = base + 0x0856990,

    .SRAN_CANDIDATE_CHECK     = base + 0x07f30f6,
    .RESULT_OPTIONS_FN       = base + 0x0868c30,
    .RETRY_OPTIONS_FN        = base + 0x0868380,
    .PACEMAKER_OPTIONS_FN     = base + 0x0a04ba0,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x08db510,
    .RANDOM_TICKET_DATA_FN    = base + 0x0856aa0,

    .SUB_MOVIE_INIT_RETURN    = base + 0x08d01ee,
    .BGA_INIT_FN              = base + 0x08d0020,
    .MOVIE_ENABLED_RETURN     = base + 0x08e5d08,
    .MOVIE_TEXTURE_FN         = base + 0x0a2be60,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x0a2c020,
    .ELEMENT_TEXTURE_FN      = base + 0x0319a30,
    .SUB_TITLE_CALL_RETURN    = base + 0x08dbb01,
    .SUB_TITLE_DRAW_RETURN    = base + 0x0a09693,
    .GET_GAME_MODE_FN         = base + 0x091b580,
    .CONCENTRATION_SHOW_FN    = base + 0x0998820,
    .PLAY_SCENE_DRAW_FN       = base + 0x08db8f0,
    .KEY_LIGHT_POSITION       = base + 0x08dc589,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x0998560,
    .PLAY_LAYER_CREATE        = base + 0x031a8e0,
    .BGA_UPDATE_FN            = base + 0x08cf5e0,
    .PLAY_ELEMENT_FIND        = base + 0x031a000,
    .COVER_POSITION_FN        = base + 0x08e2510,
    .COVER_CONTROLLER_STRIDE  = 0x38,
    .GET_SUDDEN_POSITION      = base + 0x08698f0,

    .GAUGE_RESET              = base + 0x09480e0,
    .GAUGE_DELTA_SETUP        = base + 0x0948c10,
    .GAUGE_JUDGMENT           = base + 0x09477d0,
    .GAUGE_TICK               = base + 0x0948d70,
    .GAUGE_APPLY_DELTA        = base + 0x0948a90,
    .GAUGE_TICK_MS            = base + 0x07f8d90,
    .GAUGE_VALUES             = base + 0xbc61ca0,
    .GAUGE_PERCENT_CALL       = base + 0x08db16e,
    .ELEMENT_POSITION_FN      = base + 0x0317b70,
    .ELEMENT_SIZE_FN          = base + 0x0318200,
    .GAUGE_SPECIAL_STATE      = base + 0xbc5d0a8,
    .GAUGE_ARTWORK            = base + 0x08da4b6,
    .HLS_SHADER_SOURCE        = base + 0x0dfa540,
    .GAUGE_RESULT_CLEAR       = base + 0x09050f0,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x0947050,

    .NOTE_DRAW_FN             = base + 0x07f44f0,
    .NOTE_BATCHES             = base + 0x032f540,
    .NOTE_SPRITE_CREATED      = base + 0x0322800,
    .NOTE_BATCH_DRAW          = base + 0x032f6bf,

    .GAME_MODEL               = base + 0x1012fb0,
    .GAME_STATE               = base + 0xb5b1dc0,
    .INPUT_MANAGER            = base + 0xbc73e30,
    .PLAYER_BLOCK             = base + 0x3235e58,
    .SCORES_P1                = base + 0x32646cc, // player block + 0x2e874; 0x30-byte scores
    .SCORES_P2                = base + 0x70caf8c, // player stride 0x3e668c0
    .RIVAL_SCORES_P1          = base + 0x3c01670, // player block + 0x9cb818
    .RIVAL_SCORES_P2          = base + 0x7a67f30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb5b2a00, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb37245c,
    .RANDOM_DATA              = base + 0xb0cd230,
    .PLAY_STATE               = base + 0xb0cb110,
    .PLAY_SESSION             = base + 0xb4849c0,
    .DEAD_STATE               = base + 0xb484570,
    .SUB_MOVIE_CLIP           = base + 0xb483db0,
    .PLAY_COVER_POS           = base + 0x1010ac8,
    .PLAY_NOTE_POS            = base + 0x0ff88d0,
    .PLAY_BEAM_POS            = base + 0x100ffc0,
    .PLAY_EFFECT_POS          = base + 0x100f390,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x100f7a0,
    .PLAY_JUDGE_POS           = base + 0x1010528,
    .PLAY_FS_POSITIONS        = base + 0x10106d0,
    .PLAY_RED_LINE_STATE      = base + 0xb485e50,
    .HI_SPEED_STATE           = base + 0xb38b380,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x07f57d3,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x07f58ac,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x07f58ef,
    .AUDIO_PLAY_FN            = base + 0x0a5b1b0,
    .AUDIO_PLAY_RETURN        = base + 0x05a4d75,
    .AUDIO_GET_VOICE_FN       = base + 0x0a5a4a0,
    .AUDIO_MIX_GAIN           = base + 0x04a220b,
    .AUDIO_GLOBAL_MIX         = base + 0x0495722,
    .CUSTOM_AUDIO_START       = base + 0x0a5b283,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x0946460,
    .CUSTOM_AUDIO_LOAD        = base + 0x0a5aff0,
    .CUSTOM_AUDIO_NAMES       = base + 0x0d79e40,

    .GETRANK_RESP_FN          = base + 0x0a9c480,
    .GETRANKSUB_RESP_FN       = base + 0x0a9d220,
    .CRATE_RESP_FN            = base + 0x0a9bea0,
    .QUEUE_NOSAVE_FN          = base + 0x0595320,
    .NOSAVE_REQ_FN            = base + 0x0a9dd20,
    .NOSAVE_RESP_FN           = base + 0x0a9dd10,
    .NOSAVE_COMPLETE_FN       = base + 0x0576810,
    .QUEUE_APPOINT_FN         = base + 0x05944b0,
    .APPOINT_REQ_FN           = base + 0x0a9bab0,
    .XRPC_READ_ATTR_FN        = base + 0x0a7f030,
    .XRPC_READ_STR_ATTR_FN    = base + 0x0a7f240,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x0a7ef60,
    .GET_PLAYER_SCORE_FN      = base + 0x05819a0,
    .GET_RIVAL_SCORE_FN       = base + 0x05857e0,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x0587100,
    .GET_STORE_TOP_FN         = base + 0x0586060,
    .GET_CLEAR_RATE_FN        = base + 0x057e080,
    .GET_FC_RATE_FN           = base + 0x057fc60,
    .GET_HC_RATE_FN           = base + 0x05800f0,
    .GET_EXH_RATE_FN          = base + 0x057f700,
    .IS_BATTLE_MODE_FN        = base + 0x0869a60,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x0864db7, // Music Select DJ level
        base + 0x0864ec2, // Music Select player score/rank summary
        base + 0x0865086, // Music Select player clear lamp
        base + 0x0865487, // Music Select rival score/rank summary
        base + 0x08655c6, // Music Select rival clear lamp
        base + 0x0865675, // Music Select player EX score
        base + 0x0865950, // Music Select target score/rank
        base + 0x07db6de, // Music Select pacemaker rival compare
        base + 0x07dba4e, // Music Select pacemaker rival availability
        base + 0x07fc1cf, // Music Select SCORE DATA panel visibility
        base + 0x07fb45f, // Music Select score/rival subpanel visibility
        base + 0x07ce408, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x0a05f6e, // music.appoint & pacemaker gate
        base + 0x08dcd02, // play-scene pacemaker graph draw
        base + 0x08dcf57, // play-scene target score diff display
        base + 0x0a16aa4, // pacemaker target/ghost availability
        base + 0x08f6038, // result-screen pacemaker target display
        base + 0x0904a94, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x08f6781, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x08f6516, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x080699b, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x0806b4b, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x0806bf5, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x08069d0, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x07ce430, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x07fbfe0, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x0864d70, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x0865920, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x07fd7e0, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x0904f40, // Result miss count (-1 if invalid)
});
