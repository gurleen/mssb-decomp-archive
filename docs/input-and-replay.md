# Controller input and replay in GYQE01

The original game already records inputs during a play. These notes distinguish what the matching code records from what we still need to verify for rollback multiplayer. Function names and data offsets refer to the USA Rev 0 build.

## From controller to simulation

1. [The main loop](../src/static/static_80008E00.c) calls [`fn_800A9520`](../src/static/static_800A94C4.c) before dispatching the [frame tasks](../src/static/static_800B0A14.c). It runs `PADRead` and `PADClamp`, then updates four 32-byte [pad records](../include/static/pad_state.h) at DOL address `0x803C77B8`. Button edges and repeats depend on previous polls. Each record also holds stick and trigger values, connection status and motor state.
2. [`fn_3_5AE0C`](../src/game/rep_D18.c) starts a match by calling [`fn_3_6D4A0`](../src/game/rep_10E8.c). This clears the button, stick and trigger fields of all four `g_Controls` entries. It calls `fn_800A97D0(16, 30)` to set direction handling.
3. [`fn_3_5B0C4`](../src/game/rep_D18.c) increments the frame count even when a pause or delay skips `fn_3_5ACA0`. Within that simulation function, `fn_3_FF4C` precedes controller processing. Record both poll order and simulation step when tracing a game.
4. [`fn_3_6D304`](../src/game/rep_10E8.c) translates the four ports into 16-byte [`InputStruct` records](../include/game/controls.h) at game REL `.bss` offset `0x32848`. The `repeatButtonInput` mask comes directly from the pad. The game modifies the held and pressed masks separately. It treats analog L/R values of at least 120 as presses and suppresses duplicate edges using the previous held mask. `fn_3_6CD88` computes stick angle and magnitude.
5. `fn_3_6C938` returns zero in demo mode. Otherwise it returns the first matching team or minigame port, numbered from one. Its helper `fn_3_6CC30` filters inactive ports and selects held, newly pressed or repeating buttons. `fn_3_6C854` suppresses rumble during replay.

Include the [match options](../include/static/game_options.h) when reproducing a play. The 40-byte record at `0x800E8754` ends just before the [menu state](../include/menus/scene.h) at `0x800E877C`. Each port has a seven-byte record at `0x07 + 7 * port`. Auto-running, auto-fielding, drop spots and easy batting use bytes 2, 3, 4 and 6 within that record. The [options screen](../src/static/static_80048EB8.c) can map a player's settings through `g_d_GameSettings.PlayerPorts`, so record that mapping too.

[Minigames](../src/game/rep_31A0.c) select generated input by role and port. The four arrays in [`MiniGameStruct`](../include/game/UnknownHomes_Game.h) at 0x1DBC, 0x1DC0, 0x1DC4 and 0x1DC8 are the batting, running, pitching and fielding flags. [Chain Chomp Sprint](../src/game/rep_36D8.c) clears all four running flags in `fn_3_13C790`. [Wall Ball](../src/game/rep_3290.c) clears the pitching flags in `fn_3_113398`. Capture those flags and the generated input records at 0x1D7C when comparing a replay with CPU players.

### Menu and lineup input

Menu animations can temporarily block input even when the pad readings agree. [The menu entry point](../src/menus/rep_0010.c) clears four lock counters at `0x803C663C`. [The lock handlers](../src/static/static_80062578.c) increment the counter on acquisition and clear the active flag and step when the last lock is released. With `g_d_GameSettings._10 == 0`, all ports share active flag zero while keeping separate counters and steps.

The [team setup](../include/static/team_setup.h) at `0x8034E9A0` keeps four signed port assignments at offset `0x46F8`. On each call to [`fn_2_664`](../src/menus/rep_0010.c), a locked slot or an assignment of -1 clears that slot's held, pressed and repeating button masks. Otherwise the menu copies them from the assigned port. These four copies start at `0x472C` with six bytes per slot. The same setup record supplies both captain IDs at `0x46E0`, their roster slots at `0x4709`, team logos at `0x470D` and initial stars at `0x470F`.

For a trace that crosses team selection, capture the counters and [`PadLock`](../include/static/static_80062578.h) at `0x803C66B0`. The port-to-team mapping starts at offset 0x59. Starting a step clears one column of 14 animation states. [Menu initialization](../src/menus/rep_0278.c) clears all 84 states in `fn_2_1BAC`, while `fn_2_1F30` also has a path that clears just the first six. These are useful checkpoints for comparing two runs.

The [game options menu](../src/static/static_8004A1BC.c) polls both teams in order. In step 2, [`fn_800494CC`](../src/static/static_80048EB8.c) accepts a port assigned to either player and moves the shared cursor. In step 3, `fn_80049220` checks the same team's assignment and moves that team's cursor. Both handlers return while either animation step is pending. A vertical move starts animation 0x30, so the second handler call in the same frame can observe a new lock. Preserve the call order when replaying simultaneous input.

### Pause input

[PauseState](../include/static/pause_menu.h) at `0x803297E0` starts with four six-byte button records. Two lineup swap pairs follow at `+0x18`. [`fn_3_AD8CC`](../src/game/rep_1A80.c) selects a player mode at `+0xCFA2` on entry and calls `fn_3_AD3BC` in phase 4. That function clears the three inactive records. It leaves the swap pairs intact.

For live input, the destination is the active team’s slot. The source is `g_Controls[g_GameLogic.teams[team]]`. Held, newly pressed and repeated buttons can all differ. When `lbl_3_common_bss_34C90._201` is set, the script puts the same generated button mask into all three fields. Record the active team, port mapping, phase and script counters at `+0x206` through `+0x208` when replaying through this menu. A pad trace alone cannot reproduce a scripted selection.

## What the built-in replay preserves

[`rep_1330.c`](../src/game/rep_1330.c) saves the starting state of a play in `g_Stats._44` and records the two team-to-port mappings in `g_Stats._3F`. The playback path can keep a separate copy of live state in `g_ReplayCopies` to restore afterward.

[`g_ReplayLogic`](../include/game/replay_state.h) occupies 0x4B00 bytes at game REL `.bss` offset 0x24C04. It holds 1,200 pairs of eight-byte inputs. Each player's record has the following layout.

| Offset | Type | Meaning                                  |
| ------ | ---- | ---------------------------------------- |
| 0x00   | s16  | Stick angle                              |
| 0x02   | u16  | Held buttons with Start cleared          |
| 0x04   | u16  | Newly pressed buttons with Start cleared |
| 0x06   | s8   | Stick X                                  |
| 0x07   | s8   | Stick Y                                  |

Both recording functions mask buttons with `0xEFFF`. Playback in `fn_3_7C4E4` recomputes stick magnitude. The records omit analog trigger distances, repeat timing and controller connection changes. They cannot reproduce every input that reaches the menus or game.

### Playback and camera state

[The game module](../src/game/replay_state.c) allocates the following objects in its `.bss`. Offsets are relative to that section. The two copies of a play are separate from the camera and the scripted movement of actors.

| Offset    | Bytes    | Contents                                                                  |
| --------- | -------- | ------------------------------------------------------------------------- |
| `0xD714`  | `0x780`  | [Stadium collision state](../include/game/rep_D0.h)                       |
| `0xDE94`  | `0x4`    | Pointer to the camera record selected by [rep_720](../src/game/rep_720.c) |
| `0x10988` | `0x4`    | Active camera pointer                                                     |
| `0x1098C` | `0x28AC` | Camera state                                                              |
| `0x1323C` | `0x4`    | Pointer to the current scripted scene                                     |
| `0x134C4` | `0x284`  | [Scene with 13 actor records](../include/game/replay_scene.h)             |
| `0x13748` | `0x45F0` | Live state saved before playback                                          |
| `0x24C04` | `0x4B00` | Two controller records per frame                                          |
| `0x29704` | `0x4634` | Replay counters and flags, then the starting snapshot at `0x29748`        |

[Game setup](../src/game/rep_D18.c) sets the scene pointer to `0x134C4`. The [scene routines](../src/game/rep_A00.c) clear thirteen 0x2C-byte entries. The [camera script](../src/game/rep_3090.c) writes destination vectors and movement parameters into those same entries. Include the scene and its pointer when testing a restore during a camera script. The 19 snapshot fields below do not cover them.

The original game REL has no direct relocation into the intervening ranges at `0xDE98` (0x2AF0 bytes), `0x13238` (4 bytes), `0x13240` (0x284 bytes) or `0x17D38` (0xCECC bytes). They remain reserved separately. Their purpose and any indirect access are unknown.

### Live state and replay offsets

The eleven [live globals](../src/game/play_state.c) occupy 0x3D88 bytes beginning at offset 0x2DD38 in the game REL's `.bss`. The first 0x3D88 bytes of [`ReplayState`](../include/game/UnknownHomes_Game.h) contain the same fields in a different order. Compare each field separately when checking a restore. For example, the live ball is at 0x2FA58 and its copy starts 0x244 bytes into the snapshot.

| Game REL `.bss` | Live variable     | Replay offset | Snapshot member |    Bytes |
| --------------: | ----------------- | ------------: | --------------- | -------: |
|       `0x2DD38` | `g_Runners`       |      `0x3838` | `runners`       | `0x0550` |
|       `0x2E288` | `g_Fielders`      |      `0x2290` | `fielders`      | `0x15A8` |
|       `0x2F830` | `g_Batter`        |      `0x1FB4` | `batter`        | `0x00B0` |
|       `0x2F8E0` | `g_Pitcher`       |      `0x1E3C` | `pitcher`       | `0x0178` |
|       `0x2FA58` | `g_Ball`          |      `0x0244` | `ball`          | `0x1BF8` |
|       `0x31650` | `g_RunningLogic`  |      `0x2270` | `runningLogic`  | `0x0020` |
|       `0x31670` | `g_FieldingLogic` |      `0x2120` | `fieldingLogic` | `0x0150` |
|       `0x317C0` | `g_Scores`        |      `0x017C` | `scores`        | `0x00C8` |
|       `0x31888` | `g_Strikes`       |      `0x0158` | `strikes`       | `0x0024` |
|       `0x318AC` | `g_GameLogic`     |      `0x0000` | `gameLogic`     | `0x0158` |
|       `0x31A04` | `g_AiLogic`       |      `0x2064` | `aiLogic`       | `0x00BC` |

The next live global, `g_UnkSimulation_31AC0`, contains the random seed and delay counters. The replay copy functions skip it. Capture those 12 bytes separately in a rollback test.

The remaining eight copies complete the 0x45F0-byte snapshot. [The replay code](../src/game/rep_1330.c) uses the same 19 fields to save and restore both the start of a play (`fn_3_7CF88` and `fn_3_7C9D8`) and the live state preceding playback (`fn_3_7C7AC` and `fn_3_7C1FC`).

| Live address or offset | Live variable            | Replay offset | Snapshot member     | Bytes    |
| ---------------------- | ------------------------ | ------------- | ------------------- | -------- |
| Game `0x32234`         | `lbl_3_common_bss_32234` | `0x3D88`      | `animationFlags`    | `0x0006` |
| Game `0x32230`         | `lbl_3_common_bss_32230` | `0x3D8E`      | `animation32230`    | `0x0004` |
| Game `0x32220`         | `lbl_3_common_bss_32220` | `0x3D92`      | `animation32220`    | `0x000E` |
| Game `0x31ACC`         | `g_UnkThrowing_31ACC[0]` | `0x3DA0`      | `throwState`        | `0x0014` |
| Game `0x31EAC`         | `g_UnkAnimation_31EAC`   | `0x3DB4`      | `fielderAnimations` | `0x02F4` |
| Game `0x321A0`         | `lbl_3_common_bss_321A0` | `0x40A8`      | `runnerAnimations`  | `0x0080` |
| DOL `0x803537E4`       | `lbl_803537E4`           | `0x4128`      | `playerStats`       | `0x02AC` |
| DOL `0x803535C8`       | `lbl_803535C8`           | `0x43D4`      | `pitcherStats`      | `0x021C` |

Game offsets are relative to the game REL's `.bss`. DOL addresses are absolute. The [animation code](../src/game/rep_E08.c) clears the throw type in four records. Each replay path copies just the first 20-byte record, including the destination, fielder index, throw type and animation ID. Whether the other three affect a later frame still needs testing. The game restores stadium objects separately.

The [HUD state](../include/game/hud_state.h) at 0x32724 contains both pointers and animation progress. The [match state](../src/game/match_state.c) at 0x32888 includes the history used by [rep_12D0](../src/game/rep_12D0.c). The [roster record](../include/game/roster_state.h) at 0x37400 has nine pairs and nine five-byte entries. The 19 snapshot copies omit these records. Their role in full-game replay needs testing.

The [model code](../src/static/model.c) also keeps a separate 0x204C-byte backup at DOL address `0x8036C4FC`. The start-of-play path calls `fn_8001B2D0` to save all 13 [actor records](../include/static/model_work.h) from `lbl_8036E548.actorData` at `0x8036F14C`. On restore, `fn_8001B224` copies them back and restarts animations for eligible actors. The records contain pointers, so the raw bytes depend on the layout of the running game.

## Random state and frame order

Before a match, [`fn_2_708`](../src/menus/rep_0010.c) adds `OSGetTick()` to the unsigned seed at `lbl_803CB750`. [`randRange_FUN_80042bf0`](../src/static/orderchange.c) and [`fn_2_14F8`](../src/menus/rep_0278.c) share [the same generator](../include/menus/random.h). Both use the high 16 bits of the next word to select an inclusive value and skip the draw when the bounds are equal. The [team and stadium selection routines](../src/static/mb_subfunc.c) can draw again to reject a duplicate or locked choice.

[MusyX](../src/Musyx/snd_service.c) has a separate random stream. `sndRand` multiplies `last_rnd` at `0x803CBB70` by `2822053219` modulo 2³² and returns bits 6 through 21. [Sound macros](../src/Musyx/synthmacros.c) advance that stream. `mcmdRandomKey` takes one draw for random detuning when enabled, then always takes a draw for the key, even if the endpoints are equal. A replay that restores sound state should preserve this word separately from the game seed.

[Audio DMA](../src/Musyx/hw_dolphin.c) records the last interrupt tick. `salGetStartDelay` converts the elapsed ticks to microseconds. [The DSP command builder](../src/Musyx/hw_dspctrl.c) charges delays beyond 200 µs against the current audio frame. When a voice would exceed the budget, it sends message 1 for that voice, lower priorities and the remaining active studios. [The synth callback](../src/Musyx/synth.c) calls `voiceKill` for that message. To reproduce audio state, replay the same interrupt timing or record this delay for each command list. No effect on gameplay has been established.

For a sound replay check, start from the same active macro list, wait queue and `macRealTime`. `macHandle` saves the next voice before processing the current one because a command can remove it from the list. Compare the resulting random word, the order of [voice allocations](../src/Musyx/synthvoice.c), and the 32-bit source IDs. [Effects](../src/Musyx/synth.c) set bit 31 of their source ID, while [sequenced notes](../src/Musyx/seq.c) encode the group, program and percussion flag there. Truncating to 16 bits can change which sound gets replaced at the voice limit.

The [scene dispatcher](../src/menus/rep_0200.c) saves the previous step and substep when switching scenes. The [menu tasks](../src/menus/rep_0010.c) accumulate pressed buttons on the first two ports and clear them after a consumer marks that port. A menu snapshot needs these [pending buttons and consumption flags](../include/menus/scene.h) along with the step counters. When replaying from the menus, capture the tick contribution at each call or restore the seed immediately after it. When starting from a match snapshot, check the resulting rosters, stadium and home team.

[`fn_3_FF4C`](../src/game/rep_540.c) advances both ball random values before `fn_3_6D304` reads the controllers. Each update keeps the low 15 bits. At the end of `fn_3_5B0C4`, `lbl_3_data_228` receives the two current values at offsets 0x08 and 0x0C, even on a skipped simulation step. Trace these writes separately from the frame counter at offset 0x00, which increments only when `fn_3_5ACA0` runs.

[`fn_3_5A87C`](../src/game/rep_D18.c) seeds `g_UnkSimulation_31AC0.randomState` from `FrameCountWhileNotAtMainMenu`. [`random_fn_3_9EE24`](../src/game/rep_1838.c) updates that unsigned word using the frame counter, both ball random values and the requested bound. Its division uses the previous word as an unsigned value. The simulation delay flag and countdown share this 12-byte object at game REL `.bss` offset 0x31AC0. The two input records alone carry none of this state.

[CPU pitcher changes](../src/game/rep_868.c) also consume this state. `fn_3_1D86C` checks the current pitcher against the stamina threshold and builds a list of eligible roster slots. It prefers players from a different character class. For a replay across a substitution, compare the eligible IDs in order, the random draw bound, the proposed positions and the change flag for the fielding team.

[Minigame selection](../src/game/rep_31A0.c) can advance this same random state before the first pitch. `fn_3_10F684` draws once per CPU slot with a shrinking bound and marks each chosen entry unavailable. Other paths in `fn_3_10BE7C` call [`fn_3_9E078`](../src/game/rep_1838.c) with `useGameRandom` set to zero. This selects `random_fn_3_9EE24`. A bound of one returns zero without advancing the state. For a replay that includes team selection, compare the first draw's bound and result, the character IDs and CPU flags per port, and the random state after selection.

The [stadium object system](../src/game/rep_1D58.c) starts its own generator from `rand()`. `fn_3_B7F70` updates the seed with `(5 * seed + 1) % 32768` and returns the remainder modulo the absolute range. `fn_3_B9124` saves the seed alongside the object copy and `fn_3_B908C` restores both. Track both the live and saved seeds at offsets 0x66 and 0x68 of `lbl_3_common_bss_350E4` when replaying a play that touches stadium objects.

## State shared across modules

The [roster](../src/static/roster.c) holds nine character records per team at `0x80353BE0`. Each [lineup entry](../include/static/lineup.h) at `0x80354720` records a roster index, batting slot, field position and presence flag. [Team loading](../src/game/rep_0.c) initializes the slot and position to 10 and sets the flag when it finds the player in the order. [Game setup](../src/game/rep_1188.c) uses `team = i ^ g_GameLogic.homeTeamInd` and reserves row zero of `battingOrderAndPositionMapping` for the pitcher. Compare both the lineup and this mapping when replaying a substitution or switching home and away teams.

The five [scoring tables](../src/static/player_stats.c) occupy consecutive addresses in the DOL. Only the two stat tables appear in the 19 replay copies above. The [scoring code](../src/game/rep_12D0.c) also updates three other tables.

| DOL address  | Bytes    | Contents                                                          | When to check for divergence                                         |
| ------------ | -------- | ----------------------------------------------------------------- | -------------------------------------------------------------------- |
| `0x80353260` | `0x0048` | Nine lineup slots per team                                        | Change a fielding position or make a substitution                    |
| `0x803532A8` | `0x0320` | Up to 100 play records per team                                   | Record a result, including the shift when a team reaches 100 entries |
| `0x80353A90` | `0x0108` | Inning totals, pitcher and catcher lists, winning pitcher and MVP | Change pitchers or finish an inning                                  |

For a rollback test, restore before the event, replay the same inputs and compare these regions with an uninterrupted run. The [scoreboard](../include/game/scoreboard.h) also has overlapping fields. `fn_3_76C78` scans 50 batter slots starting at offset 0xA0. The final 20 bytes overlap the first team's pitcher list at 0xBE. Compare the underlying bytes once.

The [live-ball task setup](../src/game/rep_1668.c) uses three bytes at offsets 0x97–0x99 in `lbl_3_common_bss_32724`. The first prevents another live-ball task from being queued. Toy Field uses a different callback. Outside Practice, a pending request at 0x99 can also queue `fn_3_93D5C` or set 0x98 to 2. This second check runs even when the ball is no longer live. Compare pending callbacks and their order when testing state restoration.

The DOL and the three RELs share [`SceneGlobals`](../include/static/scene.h) at 0x80366158. Trace the byte at offset 0x28 when comparing frame order. For example, [particle delays and spawner timers](../src/game/rep_1FD8.c) count down only when this byte is zero. The rumble setting at 0x1F is read by the [controller code](../src/game/rep_10E8.c).

The first three words are heap boundaries. The [module loader](../src/static/static_800096DC.c) takes the initial pair from the graphics state and records the new low boundary after linking a module. For a portable replay test, compare allocation offsets relative to the arena base. Raw addresses can change across runs.

## Fielding during a throw

In [the fielding update](../src/game/rep_AC8.c), `fn_3_39EB0` can call `fn_3_35E1C` when `framesSinceThrowStarted` reaches 2. The search takes the first two players in slots 0 through 5 who are neither the thrower nor covering a base (state 2). When the game assigns action 25, compare the chosen player in `g_FieldingLogic._0C2`, that player's action and the state in `_0F8`. Preserve the throw timer and the base assignments when restoring a play.

**Native port hazard.** The original distance filter reads both entries even when the second index is -1. In the GYQE01 memory layout, that read at `fn_3_35E1C + 0x290` lands on `g_Runners[2]` at offset 0xB4. It can only set the missing index to -1 again. Skip negative indices before the array access in a native build. To reproduce this in the game module, let `fn_3_4C9C8` assign four bases from an empty fielding state with horizontal angle 0x300. On a throw from slot 0 to slot 2, the only remaining candidate is slot 3. The same setup with angle 0x500 leaves slot 5.

## Checking WebAssembly against the original game

Run the tests from the repository root with the original GYQE01 `main.dol`, extracted RELs and `aaaa.dat`, Python with `unicorn==2.1.4`, Node, Clang with wasm32 support and `wasm-ld`. Set `CLANG` or `WASM_LD` to select an executable. With Zig installed, use `WASM_LD=zig` to use its linker.

```sh
python3 tests/wasm/mission_replay.py
python3 tests/wasm/options_replay.py
python3 tests/wasm/runner_distances.py
python3 tests/wasm/practice_replay.py
python3 tests/wasm/rollback_game.py
python3 tests/wasm/player_parameters.py
python3 tests/wasm/pitch_replay.py
python3 tests/wasm/video_blocks.py
python3 tests/wasm/movie_tiles.py
python3 tests/wasm/disc_stream.py
python3 tests/wasm/sprite_fans.py
python3 tests/wasm/minigame_frames.py
python3 tests/wasm/stadium_visibility.py
python3 tests/wasm/stadium_models.py
python3 tests/wasm/charge_texture.py
python3 tests/wasm/particle_emitter.py
python3 tests/wasm/challenge_slots.py
python3 tests/wasm/roster_cancel.py
```

### Cancelling a team selection

The [roster test](../tests/wasm/roster_cancel.py) compares 2,212 calls to [`fn_2_CE44`](../src/menus/rep_0318.c) with the original menus REL. It varies the input port, all 11 cursor values, controller locks, team readiness, game mode and roster contents. It compares the lineup, availability flags, menu state, and requests for audio, controller feedback and character updates. Those requests are recorded without running their handlers.

Rotating the position map makes each of the nine player cursors point to every roster slot. The test checks 432 individual removals and 18 full resets per port. During a full reset the PowerPC code clears the byte before the 54 availability flags for ID −1 and the byte after them for ID 54. Removing an individual entry skips ID −1 but still clears the byte for ID 54. The `availabilityWithSentinels` view in [`TeamSetup`](../include/static/team_setup.h) covers all 56 bytes.

### Challenge animation slots

The [slot test](../tests/wasm/challenge_slots.py) compares [`fn_1_CDC8`](../src/challenge/rep_0610.c) with the original Challenge REL. It covers the four character IDs queued by the caller, both hands, seven modes, nine pairs of timer states and four patterns of available model nodes. A separate case checks removal of a cancelled callback. These 2,017 calls compare the selected side, timer order, animation IDs, source lists, node indices and cancellation flag. Timer queries return scripted values and the test records binding requests before the models are drawn.

### Particle growth and removal

The [particle test](../tests/wasm/particle_emitter.py) compares 2,304 updates of [effect 0x26](../src/game/rep_3880.c) with the original PowerPC routine. The original table supplies 896 single updates and 32 complete effects with 11 particles over 36 frames. Both particle types normally start at zero and grow to the same size. An additional 256 updates use distinct nonzero starting sizes and different targets on both platforms, so a swapped table row or an omitted subtraction changes the result. Each frame checks the exact bits of the Y coordinate, width and height, plus alpha, timers, list links, counts, flags and completion result.

The sort callback alternates between keeping and reversing the list, which exercises changes to the head pointer. The test records depth, blend, size and draw calls. It does not run the camera-depth sort or render pixels.

### Charge texture and trail

The [charge test](../tests/wasm/charge_texture.py) compares [`fn_3_C1344`](../src/game/rep_1F58.c) from the original game REL with WebAssembly for 2,048 inputs. It checks both slots, all 64 texture bytes, the timer, charge level, effect flag, callback order and queued trail fields. Cases include missing actors, inactive slots and values around 95 and 100.

The PowerPC side runs the original sine routine and the WebAssembly side uses `Math.sin`. The test stubs the animation, particle, cache and queue calls on both sides. Unicorn skips the redundant paired-single register saves and restores. The test stops before the renderer draws the trail.

### Stadium models and draw slots

The [stadium loader test](../tests/wasm/stadium_models.py) compares [`fn_3_F6FDC`](../src/game/sta_c5.c) with the original game REL in 336 configurations. It varies the number of pitchers, balls and obstacles, the file order and the mode. Mode 7 skips the pitcher and obstacle draws. The test checks model loads, animation bindings, all 25 draw slots, the links between balls and pitchers, and the 16 by 16 texture. The model and graphics calls use stubs. Both builds receive the same 512 scripted random values and a linear texture layout.

### Stadium visibility

The [visibility test](../tests/wasm/stadium_visibility.py) runs 1,024 cases each for `fn_3_CD968` and `fn_3_C2AA0`. Both versions receive the same scripted view and projection outputs. The test compares the transformed position, every corner passed to the projection routine by its exact float bits, and the visibility result. The camera callbacks replace the matrix math. Unicorn skips only the redundant paired-single saves and restores, leaving the scalar floating-point saves and restores in place.

The original routines accept both depth boundaries at -1 and -512. They also report visible when all four corners project outside the same edge at a valid depth. The accumulated clip mask starts at zero and stays zero under bitwise AND. Preserve this behavior for replay comparisons.

### Minigame animation frames

The [frame selection test](../tests/wasm/minigame_frames.py) runs three [animation callbacks](../src/game/rep_3310.c) from the original `game.rel` and the WebAssembly build. It checks all 15 barrel slots and both Piranha Panic groups of 50 and 3 actors. Across the 284 combinations of actor and table index, it compares the entire 128-byte frame block, including the fields each callback leaves untouched. The test supplies model pointers directly and skips scene loading.

### Sprite fans

The [sprite fan test](../tests/wasm/sprite_fans.py) compares the vertices, colors and draw count sent to `fn_800B13C0` by [`fn_8000E2D4`](../src/static/static_8000BA3C.c). Its 4,096 cases cover partial, closed and hidden fans with up to 255 segments. Unicorn skips the paired-single register saves and restores after verifying their opcodes. The scalar register saves and restores still run.

The original uses the incoming values of `f26` and `f27` for the two Z coordinates. The portable version and test use zero, consistent with the startup register values. A caller with different saved registers could produce a different fan. The transform rounds the Y product first and then adds the X and Z products using fused operations. Rounding the X product separately moves a vertex by one unit in case 766.

### Disc decompression

The [disc test](../tests/wasm/disc_stream.py) runs [the game’s decoder](../src/Unknown/File_0x800a64e0.c) synchronously. It compares the output, cursor, remaining bits and error state against the DOL for 1,024 streams. Cases include overlapping copies, fields spanning two words, references before the start of the output and runs that exceed the output size.

The test also reads `orig/GYQE01/files/aaaa.dat` and compares all 3,660,296 decoded bytes with the three original RELs in the same directory. WebAssembly reads each word in big-endian order and consumes its low bits first. The test counts semaphore signals at 32 KiB boundaries with all input already in memory. It does not emulate worker scheduling or asynchronous disc reads.

### Video prediction and texture conversion

The [video test](../tests/wasm/video_blocks.py) checks the [HVQM4 decoder](../src/HVQM4/hvqm4dec.c) on 1,024 sample grids. Each produces a 4×4 block using direct, horizontal, vertical and diagonal sampling. The test compares the original PowerPC result to a rounded average and then compares WebAssembly to PowerPC. It also checks that the input, row padding and guard bytes stay unchanged.

The [texture test](../tests/wasm/movie_tiles.py) converts 512 planar YUV frames to RGB565 and RGBA8 using both [movie converters](../src/static/movie.c). The frame dimensions cover 64 combinations from 4×4 to 48×48. The test limits chroma and luma combinations to valid indices in the 1,536-byte clipping table, and checks both output boundaries and the input buffer.

The GameCube writes packed words in big-endian order. WebAssembly writes the same words in little-endian order. Swap the four bytes in each word before interpreting the result as GX tile bytes. RGB565 packs two pixels per word. RGBA8 separates the alpha/red and green/blue halves of each tile. The test acknowledges the PowerPC synchronization call and omits GX cache flushes in WebAssembly. Full playback still needs the rest of the decoder and the display path.

### Pitch decisions after a restore

The [pitch test](../tests/wasm/pitch_replay.py) runs five [pitcher AI routines](../src/game/rep_940.c) in the original game REL and in WebAssembly. The 4,096 cases span exhibition, practice, Challenge and minigame settings. Each case initializes both the [game random state](../src/game/rep_1838.c) and the [SDK seed](../src/Dolphin/MSL_C/MSL_Common/rand.c).

The WebAssembly test saves static memory after picking the mound position, predicts a different base occupancy, then restores and runs the actual pitch. It checks 19 fields, including the floating-point bits of the mound position and curve endpoint, and compares the next SDK random draw. The test covers all four pitch choices. It does not run the rest of the inning.

### Hit-by-pitch bounds

The [player parameter test](../tests/wasm/player_parameters.py) compares the twelve [player tables](../src/game/player_parameters.c) from the game REL and the character mapping from the DOL with their WebAssembly values. It then runs [the hit-by-pitch check](../src/game/rep_1200.c) in both engines for all 54 characters batting left and right. The 2,160 cases include fractional centimeters on either side of each boundary and conditions that disable the check.

### Practice controller scripts

The [practice test](../tests/wasm/practice_replay.py) uses the original `orig/GYQE01/files/game.rel`. It runs [the command interpreter](../src/game/rep_1B20.c) for seven frames with both batting assignments and every pair of directional masks. Each script holds one team's input for two frames and the other team's for four. After the message finishes, the test predicts a neutral frame, restores the practice state and scene flag, and applies the actual A press. It compares all 512 sequences against PowerPC, accounting for byte order and the address of the command list.

The [pause state](../include/game/pause_state.h) at game REL `.bss` offset 0x34C90 includes both teams' position changes. [Practice state](../src/game/mode_state.c) follows it at 0x34EF4. The test covers the interpreter and its scene flag in isolation. A complete match needs additional state and timing checks.

[Stadium state](../include/game/stadium_state.h) starts at 0x350E4. The live random seed is at offset 0x66 within this record and the saved seed is at 0x68. [Effects state](../include/game/effects_state.h) occupies 0x35154–0x355D3. Minigame state starts at 0x355D4, with the mode byte at offset 0x1A2A.

### Runner distance comparisons

The [runner test](../tests/wasm/runner_distances.py) also needs the original `orig/GYQE01/files/game.rel`. It loads the module without running its startup code, applies its relocations and checks both [Chain Chomp Sprint comparison functions](../src/game/rep_36D8.c) against WebAssembly. Each function receives 2,048 distance pairs, including close finishes.

The original rounds the right distance times 100 to single precision. A fused multiply-subtract keeps the left product exact through subtraction, then rounds the result before truncating it to an integer. Rounding both products first changes 376 of the 2,048 results per callback. These comparisons can affect which target a CPU runner chooses.

### Challenge Mode missions

The mission test runs 12 functions from the original DOL in a PowerPC emulator and the same C functions in [two WebAssembly instances](../tests/wasm/mission_replay.mjs). For each of four difficulty levels and six teams, it generates 16 rosters with different recruitment and mission flags. It compares the 0x4508-byte mission state and the results of nine query functions. Only the 54 scout table pointers need translation in these synthetic saves. The original pointers are big-endian addresses and the WebAssembly pointers are little-endian offsets.

The test then restores WebAssembly memory in each instance and repeats the three updates. Both use the same compiled module and memory layout. This covers mission logic in isolation. A running game also has controller history, random state, graphics and audio side effects.

### Team options

The original PowerPC dispatcher `fn_8004A1BC` chooses one handler for the frame, then calls it for team 0 and team 1 in that order. The [WebAssembly test](../tests/wasm/options_replay.mjs) runs the compiled C handlers in the same order. It exercises both menu phases, three game modes, six controller mappings and 12 input patterns per team. The 5,184 cases include disabled ports, pending animations, simultaneous directions and screen changes.

One instance runs with both inputs known. A second instance predicts neutral input for team 1, restores pre-frame memory and replays with the actual input. In 1,074 cases this changes the menu state. Both final states must match the original dispatcher across the ten memory regions in `REGIONS`. The test compares sound and scene requests in order and discards the predicted requests. It does not play sounds, switch scenes or simulate network timing. Each case covers one frame in isolation.

## Browser rollback

The [two-player launcher](browser.md#two-player-rollback) uses a local build of [gamecube-webgpu at 833644c](https://github.com/alishobeiri/gamecube-webgpu/tree/833644c0581bdfa31dde738074c3b977d511468f) and its pinned Dolphin submodule. The [engine](../browser/runtime/engine.patch) and [Dolphin](../browser/runtime/dolphin.patch) patches modify the GPL-2.0-or-later runtime. The project builds the PowerPC game unchanged. The patches and source build instructions are in this repository. The generated binaries stay in the local cache.

### Inputs and rewind

- The [session](../browser/netplay.js) packs each pad into 64 bits. From low to high it carries the 16-bit GameCube button mask, signed main X/Y and C-stick X/Y offsets from center, then the two unsigned trigger bytes. The host owns port 0 and the guest owns port 1.
- One timeline tick spans a video field. The single-core emulator parks the CPU after CoreTiming finishes processing the field boundary. Both pads stay fixed for every serial-interface read in that field. Display refresh, game logic and the host diagnostic poll can have different rates.
- The [simulation worker](../browser/rollback-worker.js) sends each local input one field ahead. Both players start neutral. The [timeline](../browser/rollback.js) predicts the last known remote pad for up to eight fields and then waits. A differing input restores the checkpoint from before that field and replays through the last simulated field. Replay suppresses intermediate presentations.
- The emulator has a fixed 896 MiB WebAssembly heap. The [eight checkpoint slots](../browser/runtime/CheckpointStore.h) share identical 16 KiB pages from a 224 MiB pool. Each slot can also hold up to 8 MiB of small fields. Saving or restoring fails closed if a limit is exceeded. The temporary memory card participates in state restoration. Both peers use a fixed clock origin and matching GPU FIFO timing. Floating-point arithmetic uses interpreter semantics on both execution paths because a cold JIT after a restore otherwise changes the saved drawing thread's floating-point status register.
- The audio mixer buffers stereo samples, sample rates and volume by field. A rewind discards the superseded audio. Only fields with both inputs confirmed reach the playback FIFO. The two browsers have independent output devices and clocks.
- Restoring a checkpoint defers the usual JIT cache flush. The CPU checks segment registers, page table settings, GameCube block address translations and every cached block's instruction ranges against a temporary copy of pre-restore RAM. It flushes the cache if these differ, a range falls outside main RAM or loading fails.
- Every 60 fields the peers compare a 32-bit checksum of the PowerPC program counter and all 24 MiB of GameCube main RAM. The worker replaces speculative checksums during replay and sends only confirmed ones. A mismatch stops play. A matching checksum does not prove that peripherals, graphics, audio or every register agree.

### Verification and remaining work

[Timeline tests](../tests/browser/rollback.mjs) exercise out-of-order, duplicated and retried inputs. The [worker tests](../tests/browser/netplay.mjs) use a simulated core with the actual protocol and checkpoint limit. The live channel is ordered and reliable. Lost packets can stall it until WebRTC retransmits. During a temporary disconnect the [peer](../browser/peer.js) keeps the channel for up to 30 seconds. A [matchmaker](matchmaking.md) can coordinate an ICE restart on the same connection.

[The game fixture](../tests/wasm/rollback_game.py) compares two delayed WebAssembly runs with the original PowerPC routines for 32 controller polls. The fixture checks pitcher movement and windup, a steal command, pad history, replay records and device calls. It supplies simulated input devices, including trigger values 149 and 150 on either side of the [clamp](../src/Dolphin/pad/Padclamp.c) threshold. The [live browser check](browser.md#repeatable-checks) additionally boots the complete disc twice and tests both controller ports through an Exhibition pitch.

The optional `--full-game` test drives a one-inning Exhibition through the final score and checks both players after another state comparison. The [audio test](../tests/browser/rollback-audio.mjs) checks release order and replacement of predicted samples. The [checkpoint test](../tests/browser/checkpoint-store.mjs) exercises page sharing, reuse and bounds. The [connection test](../tests/browser/peer.mjs) injects a disconnect and checks that Chrome negotiates a new ICE connection and sends data on the original channel.

The optional `--relay` test requires TURN. It checks both selected routes and forces a pause in gameplay traffic while Chrome renegotiates ICE. Local tests can use a loopback relay. Separate computers, public networks, real network outages, audio quality and graphics after a restore need further testing. A state mismatch or permanently closed channel requires starting a new game.
