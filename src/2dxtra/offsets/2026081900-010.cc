versions.push_back({
    .GAME_VERSION             = "2026081900-010",

    .DLL_CODE_SIZE            = 0x0c8f800,
    .DLL_ENTRYPOINT           = 0x0b1cccc,
    .DLL_IMAGE_SIZE           = 0xbb95000,

    .SOFT_REV_PATCH           = base + 0x094e6f9, // call replaced by `mov byte ptr [rdi+5], rev`
    .INPUT_POLL_FN            = base + 0x0a7a2f0, // IO::InputManagerIIDX vftable slot 3
    .ARENA_PHASE_PATCH        = base + 0x059e9e0, // callee of the arena phase clamp
    .MUSIC_SELECT_CTOR        = base + 0x0603ee0, // builds the mlist_sel/thumbnail textures
    .DAN_SELECT_CTOR          = base + 0x08cd420, // CDanSelectScene vftable slot 13 (scene enter)
    .SCENE_DTOR               = base + 0x096a220, // prologue pattern [pattern]
    .STAGE_RESULT_FN          = base + 0x092c2d0, // CStageResultScene vftable slot 13 (scene enter)
    .RESET_STATE_FN           = base + 0x05abed0, // clears one player's game data block
    .MSELECT_GENRE_C          = base + 0x0602d20, // renders the hovered entry's genre and title
    .MSELECT_GENRE_B          = base + 0x0602db1, // cmp music_entry::texture_genre, 0 (7 bytes, patched to jmp)
    .MSELECT_GENRE_A          = base + 0x0602e8d, // call to the wide genre text renderer
    .MSELECT_GENRE_TEXT_FN    = base + 0x05ecf80, // callee of MSELECT_GENRE_A
    .INIT_TEXT_RENDER_FN      = base + 0x05ebff0, // debug text renderer used for the boot progress line
    .BOOT_MODEL_TEXT_CALL     = base + 0x093f46b, // call that draws the boot model string
    .TITLE_MODEL_TEXT_CALL    = base + 0x09369dc, // call that draws the title-screen model string
    .TEXT_INIT_FN             = base + 0x0344880, // initialises the text property block (first callee)
    .TEXT_RENDER_FN           = base + 0x05ec370, // public wrapper around the ASCII text draw routine
    .RESULT_ARTIST_FN         = base + 0x091c3e9, // call that draws the result artist text
    .RESULT_BG_DRAW_FN        = base + 0x091c120,
    .SCENE_GRAPHICS_CLEANUP_FN = base + 0x0968a50,
    .TEXTURE_REGISTER_FN      = base + 0x0355650,
    .TEXTURE_UNREGISTER_FN    = base + 0x0355720,
    .GRAPHIC_BIND_TEXTURE_FN  = base + 0x0340520,
    .LOAD_CHART_FN_B          = base + 0x0827c60, // reads one .1 chart into the scratch buffer
    .LOAD_CHART_FN_A          = base + 0x0827d80, // sole caller of LOAD_CHART_FN_B
    .CHART_ANALYZE_FN         = base + 0x0826af0, // boot-time chart load + analyze pass
    .CHART_ANALYZE_RESULT     = base + 0x0826d13, // instruction after the chart fread (rax = bytes read, rdi = buffer)
    .CHART_CALC_RADAR_FN      = base + 0x0827610, // prologue pattern [pattern]
    .GET_APP_CONFIG           = base + 0x093b9d0, // returns CApplicationConfig
    .GET_MUSIC_DATA           = base + 0x0951fd0, // returns the music_data.bin blob
    .LOAD_AUDIO_FN            = base + 0x0a8ffa0, // prologue pattern [pattern]
    .GET_SOUND_ENTRY_FN       = base + 0x0a8fb40, // prologue pattern [pattern]
    .XRPC_APPLY_FN            = base + 0x0ab9520, // the game's wrapper around avs2-ea3 xrpc_apply
    .REG_DISPATCH_FN          = base + 0x09164e0, // builds and fires the music.reg request
    .REG_PATCH_ADDR           = base + 0x09173d5, // call that actually queues the score save request
    .SCORE_INVALID_FN         = base + 0x082e510, // shared by the result scene and the score save request
    .DAN_SAVE_FN              = base + 0x05b4270, // prologue pattern [pattern]
    .EAAPPLI_SAVE_FN          = base + 0x05b87a0, // prologue pattern [pattern]
    .MDATA_LOAD_FN            = base + 0x0934260, // CMonitorCheckScene vftable slot 15 (runs after music_data is loaded)
    .IS_BTN_DOWN_FN_A         = base + 0x081edad, // cmp autoplay flag inside the `button pressed` helper
    .IS_BTN_DOWN_FN_B         = base + 0x081ee4d, // cmp autoplay flag inside the `button held` helper
    .AUTO_BEAM_PATCH          = base + 0x0905ebb, // cmp autoplay flag in the lane beam renderer
    .AUTO_BEAM_FN             = base + 0x0905c60, // lane beam renderer; rcx -> per-player block whose first dword is the player index
    .CARD_OUT_VFUNC           = base + 0x0d77780, // CCardOutScene vftable slot 0
    .RENDERER_PRESENT_FN      = base + 0x0978350, // shared presentation routine after frame rendering
    .APPLY_RANDOM_FN          = base + 0x08236e0, // prologue pattern [pattern]
    .DARK_MODE_PATCH          = base + 0x0902658, // short `je` over the black frame tint assignment, patched to two NOPs
    .MEASURE_PATCH            = base + 0x0823f29, // branch over the measure bar draw, forced unconditional
    .BPM_BAR_PATCH            = base + 0x09019ca, // start of the bpm gradient draw, replaced by a jmp past it
    .BPM_BAR_PATCH_JMP        =        0x00000ba, // relative jump to 0x901a89
    .PLAY_FIELD_LOAD          = base + 0x081c5c0, // fills the play field note table
    .RETRY_CHECK_A            = base + 0x090fd78, // call testing the EFFECT button
    .RETRY_CHECK_B            = base + 0x090fd8a, // call testing the VEFX button
    .GHOST_TARGET_FN          = base + 0x0906819, // call that renders the '+????' ghost text
    .GRAPH_TARGET_FN          = base + 0x0a3cf15, // call that renders the 'TARGET:+????' text
    .GRAPH_CONDITION          = base + 0x0a3cecd, // gate on whether the TARGET text is drawn
    .FAIL_ANIMATION_FN        = base + 0x091058b, // call that starts the stage failed animation (dl = play it)
    .FAIL_PLAY_SFX_FN         = base + 0x09105ba, // call that plays the stage failed sound effect (rcx = sound id)
    .FAIL_DURATION_JMP        = base + 0x090ff30, // `jl` deciding whether the failed animation is still running
    .WNDPROC_FN               = base + 0x093cea0, // PropClassWindowProc
    .TIMING_HOOK_FN           = base + 0x0821730, // jump-table dispatcher that installs the judge windows
    .ATTRACT_SELECT_FN        = base + 0x08a0ed0, // picks the next attract demo chart

    .IS_SEPARATE_SCRATCH_FN   = base + 0x080a880, // whether separate FAST/SLOW for scratch option is enabled
    .SPRITE_DRAW_FN           = base + 0x034ac50, // named sprite draw helper used for s_fast and s_slow
    .JUDGE_APPLY_FN           = base + 0x08210b0, // applies a note judgment; prologue pattern [pattern]
    .JUDGE_DISPLAY_FN         = base + 0x0909f80, // updates judge, combo and FAST/SLOW state; prologue pattern [pattern]
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x0909750, // fast/slow renderer sharing the scratch renderer's caller
    .JUDGE_DRAW_FS_SC_FN      = base + 0x0909a40, // renderer referencing s_fast and s_slow
    .JUDGE_DISPLAY_INIT_FN    = base + 0x0909d10, // initializes judgment display state and judge_great_yellow sprites
    .JUDGE_PRESS_RETURN       = base + 0x0821ce1, // return after general timing judgment call; continuation pattern [pattern]
    .JUDGE_RELEASE_RETURN     = base + 0x0820c8a, // return after CN release timing judgment call; continuation pattern [pattern]
    .CN_RELEASE_INPUT_RETURN  = base + 0x0820b10, // test al, al; r13=context, r15=player, rsi=lane
    .CN_RELEASE_TIMING_RETURN = base + 0x0820b8d, // mov edi, eax; add eax, -2
    .CN_HEAD_TIMING_RETURN    = base + 0x0821bbf, // rdi=context, r14=player, rbp=lane, eax=grade
    .CHART_NOTE_COUNT_SETUP   = base + 0x08269a3, // test si, si; r15=event type, r13=chart player
    .CN_END_SPRITE_RETURN     = base + 0x0911a99, // normal CN/backspin tail sprite
    .BSS_END_SPRITE_RETURN    = base + 0x09118bb, // linked backspin tail sprite
    .HI_SPEED_RESET_PATCH     = base + 0x090a253, // xor byte ptr [rsi+28h], 1; native double-START branch
    .HI_SPEED_RESET_CONTINUE  = base + 0x090a36a, // mov rcx, rsi; call lane/green-number predicate
    .HI_SPEED_ADJUST_CALL     = base + 0x090b926, // call 0x90bc70; RCX = controller, 5 bytes
    .GET_PLAYER_OPTIONS       = base + 0x08854a0, // runtime options singleton accessor
    .IS_DOUBLE_PLAY           = base + 0x082e0f0, // SP/DP selector used by option accessors
    .GET_HI_SPEED_MODE        = base + 0x0897aa0, // selected option block +0x1c
    .GET_SAVED_HI_SPEED       = base + 0x0895b80, // option block +4 divided by native speed scale
    .SET_HI_SPEED             = base + 0x0829630, // preserves interpolation, clamps target speed

    .SRAN_CANDIDATE_CHECK     = base + 0x0822a86, // S-RAN note placement algorithm; used to override with H-RAN

    .RESULT_OPTIONS_FN        = base + 0x0896dc0, // option text: result screen, Analyze Play on subscreen
    .RETRY_OPTIONS_FN         = base + 0x0896510, // option text: subscreen chart-retry dialog
    .PACEMAKER_OPTIONS_FN     = base + 0x0a46500, // option text: pacemaker panel

    .RANDOM_SEQUENCE_DRAW_FN  = base + 0x0904d70, // native Random Sequence renderer
    .RANDOM_TICKET_DATA_FN    = base + 0x08855b0, // RandomLane::CRandomLaneTicketGameData getter

    .SUB_MOVIE_INIT_RETURN    = base + 0x08f8897, // return from mode getter before the demo-only movie layer creation
    .BGA_INIT_FN              = base + 0x08f8440, // RCX=BGA context, RDX=music, R8B=effects enabled
    .MOVIE_ENABLED_RETURN     = base + 0x090f3c8, // AL=layout video flag, passed to the song movie loader
    .MOVIE_TEXTURE_FN         = base + 0x0a62140, // movie player texture descriptor
    .MOVIE_TEXTURE_SCALE_FN   = base + 0x0a62300, // scales the descriptor for a frame child
    .ELEMENT_TEXTURE_FN      = base + 0x0343230, // sets texture on named frame child
    .SUB_TITLE_CALL_RETURN    = base + 0x0905361, // return from mode getter before calling the subscreen title renderer
    .SUB_TITLE_DRAW_RETURN    = base + 0x0a4aff3, // return from mode getter at the title renderer's own demo check
    .GET_GAME_MODE_FN         = base + 0x09493c0, // read-only shared getter; preserve original instructions for other plugins
    .CONCENTRATION_SHOW_FN    = base + 0x09c5da0, // shows/hides the native concentration background
    .PLAY_SCENE_DRAW_FN       = base + 0x0905150, // per-frame play UI draw; subscreen state is applied before this call
    .KEY_LIGHT_POSITION       = base + 0x0905de9, // call rsi: button-light position, R14 = display, RCX = sprite, EDX/R8D = x/y, EBX = half-width
    .SUBSCREEN_UI_SHOW_FN     = base + 0x09c5ae0, // hides/restores the normal subscreen controls and windows

    .PLAY_LAYER_CREATE        = base + 0x0344080, // native CLayer creation used for play frames, gauge animations and key support
    .BGA_UPDATE_FN            = base + 0x08f7ac0,
    .PLAY_ELEMENT_FIND        = base + 0x03437a0, // named-child lookup used repeatedly by frame updates and key/turntable renderers
    .COVER_POSITION_FN        = base + 0x090bc00,
    .GET_SUDDEN_POSITION      = base + 0x0897a40,

    .GAUGE_RESET              = base + 0x0975390, // initializes both players' gauges for a new attempt
    .GAUGE_DELTA_SETUP        = base + 0x0975ec0, // calculates native delta magnitudes from P1/P2 note counts
    .GAUGE_JUDGMENT           = base + 0x0974a80, // applies a judgment to a player's gauge (player, judgment 0-5)
    .GAUGE_TICK               = base + 0x0976020, // per-tick gauge update (playback tick index)
    .GAUGE_APPLY_DELTA        = base + 0x0975d40, // applies a signed raw gauge delta and handles failure (player, delta)
    .GAUGE_TICK_MS            = base + 0x08286a0, // returns the duration of one native playback tick in milliseconds
    .GAUGE_VALUES             = base + 0xb287350, // two 20-byte blocks: raw gauge value and four native delta magnitudes
    .GAUGE_PERCENT_CALL       = base + 0x09049ce, // formatter call: RBX=side, R8=layer, R9=digit names
    .ELEMENT_POSITION_FN      = base + 0x0341370, // named-child position (x, y)
    .ELEMENT_SIZE_FN          = base + 0x0341a00, // named-child dimensions (width, height)
    .GAUGE_SPECIAL_STATE      = base + 0xb282758, // two native shared gauge-info entries (16 bytes each)
    .GAUGE_ARTWORK            = base + 0x0903d16, // artwork-selection mid-hook: ESI = player, EBP/R15 = renderer-local style
    .BM2D_RENDERER            = base + 0x034d000, // BM2D renderer getter; native HLS shader pointer at +98464
    .GAUGE_RESULT_CLEAR       = base + 0x0932a60, // result/submission clear type (player); 0 = NO PLAY, 7 = FULL COMBO
    .GAUGE_DELTA_MAGNITUDE    = base + 0x0974300, // calculates one native delta magnitude (player, kind, note count)

    // Per-column note coloring: ordinary-note batches and CN/HCN sprites.
    .NOTE_DRAW_FN             = base + 0x0823e60, // draws one note/CN using player and note-column metadata
    .NOTE_BATCHES             = base + 0x0353050, // getter for two 86096-byte ordinary-note batches
    .NOTE_SPRITE_CREATED      = base + 0x034b720, // indexed sprite creation return: RAX = sprite
    .NOTE_BATCH_DRAW          = base + 0x03531cf, // renderer's inlined DrawPrimitiveUP call: RBX = batch +0x1C, RCX = device

    // offsets: data
    .GAME_MODEL               = base + 0x1080d40, // the mutable copy of the ea3 model string
    .GAME_STATE               = base + 0xacd79a0, // state block; p1_active/p2_active at +0x10/+0x14 pin it down
    .INPUT_MANAGER            = base + 0xb29a2b0, // the InputManagerIIDX singleton (its vftable pointer is written here)
    .PLAYER_BLOCK             = base + 0x3101488, // base of player 0's game data block
    .SCORES_P1                = base + 0x312f01c, // player 0 score table (player block + the score updater's displacement)
    .SCORES_P2                = base + 0x6c3f3bc, // player 1 score table
    .RIVAL_SCORES_P1          = base + 0x38f73c0, // player 0 rival score table
    .RIVAL_SCORES_P2          = base + 0x7407760, // player 1 rival score table
    .MAX_ENTRIES              =        0x00084d0, // music entries per play style in the score tables
    .D3D9_DEVICE              = base + 0xacd85e0, // IDirect3DDevice9* field assigned after CreateDeviceEx at 0x93c750 (manager +0xe0)
    .AUTO_PLAY                = base + 0xaa9479c, // autoplay flag inside the play data block
    .RANDOM_DATA              = base + 0xa7ef570, // object holding the post-random lane order
    .PLAY_STATE               = base + 0xa7ed450, // per-play score/note counters and the pacemaker target
    .PLAY_SESSION             = base + 0xaba9a30, // gameplay session block (pacemaker type, personal best, in-game flag)
    .DEAD_STATE               = base + 0xaba95e0, // per-player alive flags from the failure handler's shared getter
    .SUB_MOVIE_CLIP           = base + 0xaba8b50, // pointer cleared by native movie cleanup

    .PLAY_COVER_POS           = base + 0x107e7e8, // SUDDEN/HIDDEN/LIFT positions
    .PLAY_NOTE_POS            = base + 0x1065550, // notes and scratches positions
    .PLAY_BEAM_POS            = base + 0x107dce0, // key beam positions
    .PLAY_EFFECT_POS          = base + 0x107d0c0, // bomb positions
    .PLAY_NOTE_PREVIEW_POS    = base + 0x107d4d0,
    .PLAY_JUDGE_POS           = base + 0x107e248, // judge and combo positions
    .PLAY_FS_POSITIONS        = base + 0x107e3f0, // combined/keys/scratch positions: three consecutive 128-byte tables
    .PLAY_RED_LINE_STATE      = base + 0xabaaec0, // four X anchors, then initialization flags at +0x10; height at +0x14 is untouched
    .HI_SPEED_STATE           = base + 0xaaad6c0, // singleton returned by 0x8297e0

    .AUDIO_QUEUE_KEY_APPEND   = base + 0x0825153, // RBX = queue, sample written, count not yet incremented
    .AUDIO_QUEUE_BGM_APPEND   = base + 0x082522c, // RCX = queue, sample written, count not yet incremented
    .AUDIO_QUEUE_PLAY_RETURN  = base + 0x082526f,
    .AUDIO_PLAY_FN            = base + 0x0a90bd0, // bank/sample playback, before native voice lookup/start
    .AUDIO_PLAY_RETURN        = base + 0x05c5cb5, // ordinary play wrapper's caller is at entry RSP+0x30
    .AUDIO_GET_VOICE_FN       = base + 0x0a8fec0, // returns an owning MSVC shared_ptr through RDX
    .AUDIO_MIX_GAIN           = base + 0x04c4d3b, // XMM8 = native gain * fade; R14 = voice + 8
    .AUDIO_GLOBAL_MIX         = base + 0x04b8242, // output limiter: XMM1 gain, XMM2/3 positive/negative bounds
    .CUSTOM_AUDIO_START       = base + 0x0a90ca3, // RAX = cache slot; RSI = manager; EDI = bank; EBX = sample; BPL = loop
    .CUSTOM_AUDIO_LAYER_GAIN  = base + 0x0973710, // default select layer target, before native fades
    .CUSTOM_AUDIO_LOAD        = base + 0x0a90a10, // native system-sound file loader, including cache replacement
    .CUSTOM_AUDIO_NAMES       = base + 0x0dd4780, // native SD9 basename table, 648 bytes per record
});
