versions.push_back({
    .GAME_VERSION             = "2026112400-012",

    .DLL_CODE_SIZE            = 0x0b7de00,
    .DLL_ENTRYPOINT           = 0x0a2465c,
    .DLL_IMAGE_SIZE           = 0xc4a8000,

    .SOFT_REV_PATCH           = base + 0x0861939,
    .INPUT_POLL_FN            = base + 0x0986630,
    .ARENA_PHASE_PATCH        = base + 0x04b6950,
    .MUSIC_SELECT_CTOR        = base + 0x051d400,
    .DAN_SELECT_CTOR          = base + 0x07dff50,
    .SCENE_DTOR               = base + 0x087e800,
    .STAGE_RESULT_FN          = base + 0x08409a0,
    .RESET_STATE_FN           = base + 0x04c44b0,
    .MSELECT_GENRE_C          = base + 0x051c200,
    .MSELECT_GENRE_B          = base + 0x051c291,
    .MSELECT_GENRE_A          = base + 0x051c36d,
    .INIT_TEXT_RENDER_FN      = base + 0x0505300,
    .BOOT_MODEL_TEXT_CALL     = base + 0x0852e0b,
    .TITLE_MODEL_TEXT_CALL    = base + 0x0849fec,
    .TEXT_INIT_FN             = base + 0x0323060,
    .TEXT_RENDER_FN           = base + 0x0506290,
    .RESULT_ARTIST_FN         = base + 0x0833bd9,
    .RESULT_BG_DRAW_FN        = base + 0x0833910,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x087d010,
    .TEXTURE_REGISTER_FN      = base + 0x0339740,
    .TEXTURE_UNREGISTER_FN    = base + 0x0339810,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x031eb10,
    .LOAD_CHART_FN_B          = base + 0x07387f0,
    .PRACTICE_BGM_ENQUEUE     = base + 0x0735ce0,
    .PRACTICE_QUEUE_CALL      = base + 0x0735d3a,
    .PRACTICE_VOICE_STARTED   = base + 0x049dfab,
    .PRACTICE_SYNC_POSITION   = base + 0x0735845,
    .PRACTICE_PLAY_COMPLETE   = base + 0x0826a7e,
    .PRACTICE_RETRY_DECISION  = base + 0x08275f3,
    .PRACTICE_RETRY_BRANCH    = base + 0x082767a,
    .PRACTICE_LEAVE_BRANCH    = base + 0x0827685,
    .LOAD_CHART_FN_A          = base + 0x0738910,
    .CHART_ANALYZE_FN         = base + 0x0737680,
    .CHART_ANALYZE_RESULT     = base + 0x07378a7,
    .CHART_CALC_RADAR_FN      = base + 0x07381a0,
    .GET_APP_CONFIG           = base + 0x084f170,
    .GET_MUSIC_DATA           = base + 0x0865dc0,
    .LOAD_AUDIO_FN            = base + 0x099cd90,
    .GET_SOUND_ENTRY_FN       = base + 0x099c930,
    .XRPC_APPLY_FN            = base + 0x09c2ee0,
    .REG_DISPATCH_FN          = base + 0x082de90,
    .REG_PATCH_ADDR           = base + 0x082ec2e,
    .SCORE_INVALID_FN         = base + 0x073f180,
    .DAN_SAVE_FN              = base + 0x04cca90,
    .EAAPPLI_SAVE_FN          = base + 0x04d1760,
    .MDATA_LOAD_FN            = base + 0x08478a0,
    .IS_BTN_DOWN_FN_A         = base + 0x072f7cd,
    .IS_BTN_DOWN_FN_B         = base + 0x072f86d,
    .AUTO_BEAM_PATCH          = base + 0x081d5bb,
    .AUTO_BEAM_FN             = base + 0x081d360,
    .CARD_OUT_VFUNC           = base + 0x0c60ec8,
    .RENDERER_PRESENT_FN      = base + 0x088c670,
    .APPLY_RANDOM_FN          = base + 0x07341a0,
    .DARK_MODE_PATCH          = base + 0x0819d58,
    .MEASURE_PATCH            = base + 0x0734a09,
    .BPM_BAR_PATCH            = base + 0x08190ca,
    .BPM_BAR_PATCH_JMP        =        0x00000ba,
    .PLAY_FIELD_LOAD          = base + 0x072cff0,
    .RETRY_CHECK_A            = base + 0x08275f8,
    .RETRY_CHECK_B            = base + 0x082760a,
    .GHOST_TARGET_FN          = base + 0x081df19,
    .GRAPH_TARGET_FN          = base + 0x093e015,
    .GRAPH_CONDITION          = base + 0x093dfcd,
    .FAIL_ANIMATION_FN        = base + 0x0827e0b,
    .FAIL_PLAY_SFX_FN         = base + 0x0827e3a,
    .FAIL_DURATION_JMP        = base + 0x08277b0,
    .WNDPROC_FN               = base + 0x08506a0,
    .TIMING_HOOK_FN           = base + 0x0732140,
    .ATTRACT_SELECT_FN        = base + 0x07b33f0,

    .IS_SEPARATE_SCRATCH_FN   = base + 0x07190b0,
    .SPRITE_DRAW_FN           = base + 0x0329ab0,
    .JUDGE_APPLY_FN           = base + 0x0731ac0,
    .JUDGE_DISPLAY_FN         = base + 0x0821630,
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x0820e00,
    .JUDGE_DRAW_FS_SC_FN      = base + 0x08210f0,
    .JUDGE_DISPLAY_INIT_FN    = base + 0x08213c0,
    .JUDGE_PRESS_RETURN       = base + 0x07326f1,
    .JUDGE_RELEASE_RETURN     = base + 0x073169a,
    .CN_RELEASE_INPUT_RETURN  = base + 0x0731520,
    .CN_RELEASE_TIMING_RETURN = base + 0x073159d,
    .CN_HEAD_TIMING_RETURN    = base + 0x07325cf,
    .CHART_NOTE_COUNT_SETUP   = base + 0x0737533,
    .CN_END_SPRITE_RETURN     = base + 0x0829449,
    .BSS_END_SPRITE_RETURN    = base + 0x082926b,
    .GET_PLAYER_OPTIONS       = base + 0x0796de0,

    .SRAN_CANDIDATE_CHECK     = base + 0x0733546,
    .RESULT_OPTIONS_FN       = base + 0x07a9080,
    .RETRY_OPTIONS_FN        = base + 0x07a87d0,
    .PACEMAKER_OPTIONS_FN     = base + 0x0947600,
    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x081c470,
    .RANDOM_TICKET_DATA_FN    = base + 0x0796ef0,

    .SUB_MOVIE_INIT_RETURN    = base + 0x081114e,
    .BGA_INIT_FN              = base + 0x0810f80,
    .MOVIE_ENABLED_RETURN     = base + 0x0826c68,
    .MOVIE_TEXTURE_FN         = base + 0x096e8a0,
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x096ea60,
    .ELEMENT_TEXTURE_FN      = base + 0x03217b0,
    .SUB_TITLE_CALL_RETURN    = base + 0x081ca61,
    .SUB_TITLE_DRAW_RETURN    = base + 0x094c0f3,
    .GET_GAME_MODE_FN         = base + 0x085c620,
    .CONCENTRATION_SHOW_FN    = base + 0x08da230,
    .PLAY_SCENE_DRAW_FN       = base + 0x081c850,
    .KEY_LIGHT_POSITION       = base + 0x081d4e9,
    .SUBSCREEN_UI_SHOW_FN     = base + 0x08d9f70,
    .PLAY_LAYER_CREATE        = base + 0x0322660,
    .BGA_UPDATE_FN            = base + 0x0810540,
    .PLAY_ELEMENT_FIND        = base + 0x0321d80,
    .COVER_POSITION_FN        = base + 0x0823470,
    .COVER_CONTROLLER_STRIDE  = 0x38,
    .GET_SUDDEN_POSITION      = base + 0x07a9d40,

    .GAUGE_RESET              = base + 0x0889900,
    .GAUGE_DELTA_SETUP        = base + 0x088a430,
    .GAUGE_JUDGMENT           = base + 0x0888ff0,
    .GAUGE_TICK               = base + 0x088a590,
    .GAUGE_APPLY_DELTA        = base + 0x088a2b0,
    .GAUGE_TICK_MS            = base + 0x07391e0,
    .GAUGE_VALUES             = base + 0xbb79d20,
    .GAUGE_PERCENT_CALL       = base + 0x081c0ce,
    .ELEMENT_POSITION_FN      = base + 0x031f8f0,
    .ELEMENT_SIZE_FN          = base + 0x031ff80,
    .GAUGE_SPECIAL_STATE      = base + 0xbb75128,
    .GAUGE_ARTWORK            = base + 0x081b416,
    .HLS_SHADER_SOURCE        = base + 0x0d40540,
    .GAUGE_RESULT_CLEAR       = base + 0x0846170,
    .GAUGE_DELTA_MAGNITUDE    = base + 0x0888870,

    .NOTE_DRAW_FN             = base + 0x0734940,
    .NOTE_BATCHES             = base + 0x03372c0,
    .NOTE_SPRITE_CREATED      = base + 0x032a580,
    .NOTE_BATCH_DRAW          = base + 0x033743f,

    .GAME_MODEL               = base + 0x0f2afa0,
    .GAME_STATE               = base + 0xb4c9df0,
    .INPUT_MANAGER            = base + 0xbb8bf10,
    .PLAYER_BLOCK             = base + 0x314de58,
    .SCORES_P1                = base + 0x317c6cc, // player block + 0x2e874; 0x30-byte scores
    .SCORES_P2                = base + 0x6fe2f8c, // player stride 0x3e668c0
    .RIVAL_SCORES_P1          = base + 0x3b19670, // player block + 0x9cb818
    .RIVAL_SCORES_P2          = base + 0x797ff30,
    .MAX_ENTRIES              =        0x00088b8,
    .D3D9_DEVICE              = base + 0xb4caa30, // renderer manager + 0xe0
    .AUTO_PLAY                = base + 0xb28a48c,
    .RANDOM_DATA              = base + 0xafe5260,
    .PLAY_STATE               = base + 0xafe3180,
    .PLAY_SESSION             = base + 0xb39c9f0,
    .DEAD_STATE               = base + 0xb39c5a0,
    .SUB_MOVIE_CLIP           = base + 0xb39bde0,
    .PLAY_COVER_POS           = base + 0x0f28ab8,
    .PLAY_NOTE_POS            = base + 0x0f108c0,
    .PLAY_BEAM_POS            = base + 0x0f27fb0,
    .PLAY_EFFECT_POS          = base + 0x0f27380,
    .PLAY_NOTE_PREVIEW_POS    = base + 0x0f27790,
    .PLAY_JUDGE_POS           = base + 0x0f28518,
    .PLAY_FS_POSITIONS        = base + 0x0f286c0,
    .PLAY_RED_LINE_STATE      = base + 0xb39de80,
    .HI_SPEED_STATE           = base + 0xb2a33b0,

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x0735c23,
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x0735cfc,
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x0735d3f,
    .AUDIO_PLAY_FN            = base + 0x099d9c0,
    .AUDIO_PLAY_RETURN        = base + 0x04df185,
    .AUDIO_GET_VOICE_FN       = base + 0x099ccb0,
    .AUDIO_MIX_GAIN           = base + 0x049ed3b,
    .AUDIO_GLOBAL_MIX         = base + 0x0492252,
    .CUSTOM_AUDIO_START       = base + 0x099da93,
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x0887c80,
    .CUSTOM_AUDIO_LOAD        = base + 0x099d800,
    .CUSTOM_AUDIO_NAMES       = base + 0x0cbede0,

    .GETRANK_RESP_FN          = base + 0x09e0d80,
    .GETRANKSUB_RESP_FN       = base + 0x09e1b20,
    .CRATE_RESP_FN            = base + 0x09e07a0,
    .QUEUE_NOSAVE_FN          = base + 0x04cf730,
    .NOSAVE_REQ_FN            = base + 0x09e2620,
    .NOSAVE_RESP_FN           = base + 0x09e2610,
    .NOSAVE_COMPLETE_FN       = base + 0x04b0b90,
    .QUEUE_APPOINT_FN         = base + 0x04ce8c0,
    .APPOINT_REQ_FN           = base + 0x09e03b0,
    .XRPC_READ_ATTR_FN        = base + 0x09c1a80,
    .XRPC_READ_STR_ATTR_FN    = base + 0x09c1c90,
    .XRPC_WRITE_INT_ATTR_FN   = base + 0x09c19b0,
    .GET_PLAYER_SCORE_FN      = base + 0x04bbd70,
    .GET_RIVAL_SCORE_FN       = base + 0x04bfbb0,
    .GET_SUB_RIVAL_SCORE_FN   = base + 0x04c14d0,
    .GET_STORE_TOP_FN         = base + 0x04c0430,
    .GET_CLEAR_RATE_FN        = base + 0x04b8450,
    .GET_FC_RATE_FN           = base + 0x04ba030,
    .GET_HC_RATE_FN           = base + 0x04ba4c0,
    .GET_EXH_RATE_FN          = base + 0x04b9ad0,
    .IS_BATTLE_MODE_FN        = base + 0x07a9eb0,
    .BATTLE_SCORE_DISPLAY_RETURNS = {
        base + 0x07a5207, // Music Select DJ level
        base + 0x07a5312, // Music Select player score/rank summary
        base + 0x07a54d6, // Music Select player clear lamp
        base + 0x07a58d7, // Music Select rival score/rank summary
        base + 0x07a5a16, // Music Select rival clear lamp
        base + 0x07a5ac5, // Music Select player EX score
        base + 0x07a5da0, // Music Select target score/rank
        base + 0x071bb4e, // Music Select pacemaker rival compare
        base + 0x071bebe, // Music Select pacemaker rival availability
        base + 0x073c61f, // Music Select SCORE DATA panel visibility
        base + 0x073b8af, // Music Select score/rival subpanel visibility
        base + 0x070e878, // Music Select shop_top_info visibility
    },
    .BATTLE_PACEMAKER_RETURNS = {
        base + 0x09489ce, // music.appoint & pacemaker gate
        base + 0x081dc62, // play-scene pacemaker graph draw
        base + 0x081deb7, // play-scene target score diff display
        base + 0x0959504, // pacemaker target/ghost availability
        base + 0x0836fa8, // result-screen pacemaker target display
        base + 0x0845b14, // result-screen rival/shop ranking & info gate
    },
    .RESULT_MYBEST_INVALID_RETURN = base + 0x08376f1, // Result MY BEST SCORE_INVALID_FN call
    .RESULT_MYBEST_SCORE_RETURN   = base + 0x0837486, // Result MY BEST GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_SCORE_RETURN    = base + 0x0746deb, // Rival ranking GET_PLAYER_SCORE_FN call
    .RESULT_RIVAL_ENTRY_RETURN    = base + 0x0746f9b, // Rival ranking GET_RIVAL_SCORE_FN call
    .RESULT_SUB_RIVAL_RETURN      = base + 0x0747045, // Rival ranking GET_SUB_RIVAL_SCORE_FN call
    .RIVAL_RANK_CALC_FN           = base + 0x0746e20, // Rival ranking table builder
    .MSELECT_STORE_TOP_FN         = base + 0x070e8a0, // Music Select shop_top_info updater
    .SCORE_DATA_CALC_FN           = base + 0x073c430, // Music Select SCORE DATA calc
    .MSELECT_GRADE_FN             = base + 0x07a51c0, // Music Select wheel DJ level
    .SCORE_CLASS_BORDER_FN        = base + 0x07a5d70, // Music Select Score Class borders
    .CALC_DJPT_FN                 = base + 0x073dc30, // DJ points calc
    .GET_RESULT_MISS_FN           = base + 0x0845fc0, // Result miss count (-1 if invalid)
});
