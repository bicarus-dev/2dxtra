versions.push_back({
    .GAME_VERSION             = "2026112410-010",

    .DLL_CODE_SIZE            = 0x0c4cc00,
    .DLL_ENTRYPOINT           = 0x0af15bc,
    .DLL_IMAGE_SIZE           = 0xc5bd000,

    .SOFT_REV_PATCH           = base + 0x092ea49,
    .INPUT_POLL_FN            = base + 0x0a53560,
    .ARENA_PHASE_PATCH        = base + 0x0584350,
    .MUSIC_SELECT_CTOR        = base + 0x05eae00,
    .DAN_SELECT_CTOR          = base + 0x08ad170,
    .SCENE_DTOR               = base + 0x094b910,
    .STAGE_RESULT_FN          = base + 0x090db60,
    .RESET_STATE_FN           = base + 0x0591eb0,
    .MSELECT_GENRE_C          = base + 0x05e9c00,
    .MSELECT_GENRE_B          = base + 0x05e9c91,
    .MSELECT_GENRE_A          = base + 0x05e9d6d,
    .INIT_TEXT_RENDER_FN      = base + 0x05d2d00,
    .BOOT_MODEL_TEXT_CALL     = base + 0x091ff1b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x091711c,
    .TEXT_INIT_FN             = base + 0x0323060,
    .TEXT_RENDER_FN           = base + 0x05d3c90,
    .RESULT_ARTIST_FN         = base + 0x0900d99,
    .RESULT_BG_DRAW_FN        = base + 0x0900ad0,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x094a120,
    .TEXTURE_REGISTER_FN      = base + 0x0339740,
    .TEXTURE_UNREGISTER_FN    = base + 0x0339810,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x031eb10,
    .LOAD_CHART_FN_B          = base + 0x0805a10,
    .PRACTICE_BGM_ENQUEUE     = base + 0x0802f00,
    .PRACTICE_QUEUE_CALL      = base + 0x0802f5a,
    .PRACTICE_VOICE_STARTED   = base + 0x04a91fb,
    .PRACTICE_SYNC_POSITION   = base + 0x0802a65,
    .PRACTICE_PLAY_COMPLETE   = base + 0x08f3c3e,
    .PRACTICE_RETRY_DECISION  = base + 0x08f47b3,
    .PRACTICE_RETRY_BRANCH    = base + 0x08f483a,
    .PRACTICE_LEAVE_BRANCH    = base + 0x08f4845,
    .LOAD_CHART_FN_A          = base + 0x0805b30,
    .CHART_ANALYZE_FN         = base + 0x08048a0,
    .CHART_ANALYZE_RESULT     = base + 0x0804ac7,
    .CHART_CALC_RADAR_FN      = base + 0x08053c0,
    .GET_APP_CONFIG           = base + 0x091c2a0,
    .GET_MUSIC_DATA           = base + 0x0932ed0,
    .LOAD_AUDIO_FN            = base + 0x0a69ef0,
    .GET_SOUND_ENTRY_FN       = base + 0x0a69a90,
    .XRPC_APPLY_FN            = base + 0x0a8fe40,
    .REG_DISPATCH_FN          = base + 0x08fb050,
    .REG_PATCH_ADDR           = base + 0x08fbdee,
    .SCORE_INVALID_FN         = base + 0x080c3a0,
    .DAN_SAVE_FN              = base + 0x059a490,
    .EAAPPLI_SAVE_FN          = base + 0x059f160,
    .MDATA_LOAD_FN            = base + 0x09149d0,
    .IS_BTN_DOWN_FN_A         = base + 0x07fc9dd,
    .IS_BTN_DOWN_FN_B         = base + 0x07fca7d,
    .AUTO_BEAM_PATCH          = base + 0x08ea77b,
    .AUTO_BEAM_FN             = base + 0x08ea520,
    .CARD_OUT_VFUNC           = base + 0x0d2fdc8,
    .RENDERER_PRESENT_FN      = base + 0x0959780,
    .APPLY_RANDOM_FN          = base + 0x08013c0,
    .DARK_MODE_PATCH          = base + 0x08e6f18,
    .MEASURE_PATCH            = base + 0x0801c29,
    .BPM_BAR_PATCH            = base + 0x08e628a,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x07fa1f0,
    .RETRY_CHECK_A            = base + 0x08f47b8,
    .RETRY_CHECK_B            = base + 0x08f47ca,
    .GHOST_TARGET_FN          = base + 0x08eb0d9,
    .GRAPH_TARGET_FN          = base + 0x0a0af25,
    .GRAPH_CONDITION          = base + 0x0a0aedd,
    .FAIL_ANIMATION_FN        = base + 0x08f4fcb,
    .FAIL_PLAY_SFX_FN         = base + 0x08f4ffa,
    .FAIL_DURATION_JMP        = base + 0x08f4970,
    .WNDPROC_FN               = base + 0x091d7b0,
    .TIMING_HOOK_FN           = base + 0x07ff360,
    .ATTRACT_SELECT_FN        = base + 0x0880610,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x07e62b0,
    .SPRITE_DRAW_FN           = base + 0x0329ab0,
    .JUDGE_APPLY_FN           = base + 0x07fece0,
    .JUDGE_DISPLAY_FN         = base + 0x08ee7f0,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x08edfc0,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x08ee2b0,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x08ee580,
    .JUDGE_PRESS_RETURN       = base + 0x07ff911,
    .JUDGE_RELEASE_RETURN     = base + 0x07fe8ba,
    .CN_RELEASE_INPUT_RETURN  = base + 0x07fe740,
    .CN_RELEASE_TIMING_RETURN = base + 0x07fe7bd,
    .CN_HEAD_TIMING_RETURN    = base + 0x07ff7ef,
    .CHART_NOTE_COUNT_SETUP   = base + 0x0804753,
    .CN_END_SPRITE_RETURN     = base + 0x08f6609,
    .BSS_END_SPRITE_RETURN    = base + 0x08f642b,
    .GET_PLAYER_OPTIONS       = base + 0x0864000,

    .SRAN_CANDIDATE_CHECK     = base + 0x0800766,
    .RESULT_OPTIONS_FN       = base + 0x08762a0,
    .RETRY_OPTIONS_FN        = base + 0x08759f0,
    .PACEMAKER_OPTIONS_FN     = base + 0x0a14510,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x08e9630,
    .RANDOM_TICKET_DATA_FN    = base + 0x0864110,

    .SUB_MOVIE_INIT_RETURN    = base + 0x08de30e,
    .BGA_INIT_FN              = base + 0x08de140,
    .MOVIE_ENABLED_RETURN     = base + 0x08f3e28,
    .MOVIE_TEXTURE_FN         = base + 0x0a3b7d0,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x0a3b990,
    .ELEMENT_TEXTURE_FN      = base + 0x03217b0,
    .SUB_TITLE_CALL_RETURN    = base + 0x08e9c21,
    .SUB_TITLE_DRAW_RETURN    = base + 0x0a19003,
    .GET_GAME_MODE_FN         = base + 0x0929730,
    .CONCENTRATION_SHOW_FN    = base + 0x09a7150,
    .PLAY_SCENE_DRAW_FN       = base + 0x08e9a10,
    .KEY_LIGHT_POSITION       = base + 0x08ea6a9,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x09a6e90,
    .PLAY_LAYER_CREATE        = base + 0x0322660,
    .BGA_UPDATE_FN            = base + 0x08dd700,
    .PLAY_ELEMENT_FIND        = base + 0x0321d80,
    .COVER_POSITION_FN        = base + 0x08f0630,
    .COVER_CONTROLLER_STRIDE  = 0x38,
    .GET_SUDDEN_POSITION      = base + 0x0876f60,

    .GAUGE_RESET              = base + 0x0956a10,
    .GAUGE_DELTA_SETUP        = base + 0x0957540,
    .GAUGE_JUDGMENT           = base + 0x0956100,
    .GAUGE_TICK               = base + 0x09576a0,
    .GAUGE_APPLY_DELTA        = base + 0x09573c0,
    .GAUGE_TICK_MS            = base + 0x0806400,
    .GAUGE_VALUES             = base + 0xbc7ad60,
    .GAUGE_PERCENT_CALL       = base + 0x08e928e,
    .ELEMENT_POSITION_FN      = base + 0x031f8f0,
    .ELEMENT_SIZE_FN          = base + 0x031ff80,
    .GAUGE_SPECIAL_STATE      = base + 0xbc76168,
    .GAUGE_ARTWORK            = base + 0x08e85d6,
    .HLS_SHADER_SOURCE        = base + 0x0e0f540,
    .GAUGE_RESULT_CLEAR       = base + 0x09132a0,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x0955980,

    .NOTE_DRAW_FN             = base + 0x0801b60,
    .NOTE_BATCHES             = base + 0x03372c0,
    .NOTE_SPRITE_CREATED      = base + 0x032a580,
    .NOTE_BATCH_DRAW          = base + 0x033743f,

    .GAME_MODEL               = base + 0x102afa0,
    .GAME_STATE               = base + 0xb5cae30,
    .INPUT_MANAGER            = base + 0xbc8cf50,
    .PLAYER_BLOCK             = base + 0x324ee58,
    .SCORES_P1                = base + 0x327d6cc, // player block + 0x2e874; 0x30-byte scores
    .SCORES_P2                = base + 0x70e3f8c, // player stride 0x3e668c0
    .RIVAL_SCORES_P1          = base + 0x3c1a670, // player block + 0x9cb818
    .RIVAL_SCORES_P2          = base + 0x7a80f30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb5cba70, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb38b4cc,
    .RANDOM_DATA              = base + 0xb0e62a0,
    .PLAY_STATE               = base + 0xb0e4180,
    .PLAY_SESSION             = base + 0xb49da30,
    .DEAD_STATE               = base + 0xb49d5e0,
    .SUB_MOVIE_CLIP           = base + 0xb49ce20,
    .PLAY_COVER_POS           = base + 0x1028ab8,
    .PLAY_NOTE_POS            = base + 0x10108c0,
    .PLAY_BEAM_POS            = base + 0x1027fb0,
    .PLAY_EFFECT_POS          = base + 0x1027380,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x1027790,
    .PLAY_JUDGE_POS           = base + 0x1028518,
    .PLAY_FS_POSITIONS        = base + 0x10286c0,
    .PLAY_RED_LINE_STATE      = base + 0xb49eec0,
    .HI_SPEED_STATE           = base + 0xb3a43f0,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x0802e43,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x0802f1c,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x0802f5f,
    .AUDIO_PLAY_FN            = base + 0x0a6ab20,
    .AUDIO_PLAY_RETURN        = base + 0x05acb85,
    .AUDIO_GET_VOICE_FN       = base + 0x0a69e10,
    .AUDIO_MIX_GAIN           = base + 0x04a9f8b,
    .AUDIO_GLOBAL_MIX         = base + 0x049d4a2,
    .CUSTOM_AUDIO_START       = base + 0x0a6abf3,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x0954d90,
    .CUSTOM_AUDIO_LOAD        = base + 0x0a6a960,
    .CUSTOM_AUDIO_NAMES       = base + 0x0d8dce0,

    .GETRANK_RESP_FN          = base + 0x0aadce0,
    .GETRANKSUB_RESP_FN       = base + 0x0aaea80,
    .CRATE_RESP_FN            = base + 0x0aad700,
    .QUEUE_NOSAVE_FN          = base + 0x059d130,
    .NOSAVE_REQ_FN            = base + 0x0aaf580,
    .NOSAVE_RESP_FN           = base + 0x0aaf570,
    .NOSAVE_COMPLETE_FN       = base + 0x057e590,
    .QUEUE_APPOINT_FN         = base + 0x059c2c0,
    .APPOINT_REQ_FN           = base + 0x0aad310,
    .XRPC_READ_ATTR_FN        = base + 0x0a8e9e0,
    .XRPC_READ_STR_ATTR_FN    = base + 0x0a8ebf0,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x0a8e910,
    .GET_PLAYER_SCORE_FN      = base + 0x0589770,
    .GET_RIVAL_SCORE_FN       = base + 0x058d5b0,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x058eed0,
    .GET_STORE_TOP_FN         = base + 0x058de30,
    .GET_CLEAR_RATE_FN        = base + 0x0585e50,
    .GET_FC_RATE_FN           = base + 0x0587a30,
    .GET_HC_RATE_FN           = base + 0x0587ec0,
    .GET_EXH_RATE_FN          = base + 0x05874d0,
    .IS_BATTLE_MODE_FN        = base + 0x08770d0,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x0872427, // Music Select DJ level
        base + 0x0872532, // Music Select player score/rank summary
        base + 0x08726f6, // Music Select player clear lamp
        base + 0x0872af7, // Music Select rival score/rank summary
        base + 0x0872c36, // Music Select rival clear lamp
        base + 0x0872ce5, // Music Select player EX score
        base + 0x0872fc0, // Music Select target score/rank
        base + 0x07e8d4e, // Music Select pacemaker rival compare
        base + 0x07e90be, // Music Select pacemaker rival availability
        base + 0x080983f, // Music Select SCORE DATA panel visibility
        base + 0x0808acf, // Music Select score/rival subpanel visibility
        base + 0x07dba78, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x0a158de, // music.appoint & pacemaker gate
        base + 0x08eae22, // play-scene pacemaker graph draw
        base + 0x08eb077, // play-scene target score diff display
        base + 0x0a26414, // pacemaker target/ghost availability
        base + 0x0904168, // result-screen pacemaker target display
        base + 0x0912c44, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x09048b1, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x0904646, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x081400b, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x08141bb, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x0814265, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x0814040, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x07dbaa0, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x0809650, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x08723e0, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x0872f90, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x080ae50, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x09130f0, // Result miss count (-1 if invalid)
});
