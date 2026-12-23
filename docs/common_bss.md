# Common BSS

The [GYQE01 build](../configure.py) uses `-common off`. Some structures reserve extra space under `__MWERKS__` to reproduce the original layout. The tables below distinguish live state from inferred linker padding. Keep those reservations out of portable snapshots.

## Inflation bug

With `-common on`, MWCC emits tentative definitions as common symbols. The linker combines symbols of the same name and places them after ordinary `.bss` objects. With `-common off`, duplicate global definitions cause a link error.

In test links with MWLD GC 1.3.2, the first common symbol in a translation unit grew to the combined size of all its common symbols. The linker then allocated the remaining symbols again. Reproducing this layout requires a [CodeWarrior `.comment` section](comment_section.md). The GYQE01 build accounts for the extra space explicitly in source, so changing these reservations can shift unrelated globals.

## Menu work area

The menu REL places a texture record at 0x1034C and a camera at 0x1A81D4. The distance is 0x197E88 bytes. The loader in [challenge_map_enter](../src/menus/challenge_map_enter.c) uses only the pointers at offsets 4 and 8 of that record. No menu relocation targets the space between 0x10358 and the camera.

With MWCC GC 2.6 and MWLD GC 1.3.2, a test link with `-common on` and the normal REL linker flags reproduced the extra allocation. Declare the [work buffer](../include/menus/work.h), eight pointers, the [camera union](../include/menus/camera.h) and a leading record in that order. MWCC emits the symbols in reverse declaration order. Inspect the result of the `-r1` link with `powerpc-eabi-objdump -t`.

| Leading record size | Linked size of first symbol | Extra space |
| ------------------- | --------------------------- | ----------- |
| 0xC                 | 0x197984                    | 0x197978    |
| 0x510               | 0x197E88                    | 0x197978    |

The excess equals `sizeof(MenuWork) + 8 * sizeof(void*) + sizeof(MenuCamera)`. The second test reproduces the offsets of the camera, all eight pointers and the work buffer relative to the texture record. The original grouping remains an inference. The test does not establish whether the remaining 0x504 bytes belong to the texture record or to other globals.

[work.c](../src/menus/work.c) uses the project's `-common off` setting and reserves the inferred excess only in the MWCC build. The 0x504 bytes remain separate. The progress report counts both ranges as matched zero-initialized storage.

## Main executable selection state

Three adjacent pairs in [selection_state.c](../src/static/selection_state.c) have the same pattern. To check a pair, omit the MWCC-only reservation, declare the second object before the first, reference both addresses from the entry point, then repeat the test link above. The common symbol sizes in the object and the allocated sizes in the linked file give the following results.

| First object                  | Unlinked size | Second object              | Unlinked size | Linked size of first |
| ----------------------------- | ------------- | -------------------------- | ------------- | -------------------- |
| `VoiceState` at 0x803C5F74    | 0x20          | `CharSelectState` at 0x803C6028 | 0x94          | 0xB4                 |
| `CameraCtrl` at 0x803C60BC    | 0x40          | `CameraSet` at 0x803C639C  | 0x2A0         | 0x2E0                |
| `PadLockCounts` at 0x803C663C | 0x10          | `PadLock` at 0x803C66B0    | 0x64          | 0x74                 |

All three linked sizes reproduce the observed distances. The original file boundaries remain uncertain. The combined range from 0x803C5EE0 through 0x803C677F keeps the eight-byte section alignment required by the current build. Splitting at 0x803C663C instead moves the counters forward by four bytes. [`MatchOptionsOpen`](../src/static/match_options_menu.c) clears 0x16 bytes at 0x803C5EE0. The next object starts on a four-byte boundary at 0x803C5EF8.

## Runtime buffers

[The last block of main executable BSS](../src/static/runtime_work.c) has three more common groups. Test them by declaring the arrays and records in reverse address order with `-common on` and referencing each from the entry point. The declarations below describe the active storage before the linker increases the size of the first symbol.

| Group in address order                                            | Compiler | Size of first symbol before link | Size after link |
| ----------------------------------------------------------------- | -------- | -------------------------------- | --------------- |
| Two read requests, two write requests, `MovieRing`, `MovieBuffer` | GC 2.6   | 0x40                             | 0xD0            |
| Eight `GXTlutObj`, eight `GXTexObj`                               | GC 1.3.2 | 0x60                             | 0x160           |
| Two `sAccBuffers`, four buffer pointers                           | GC 1.3.2 | 0x18                             | 0x28            |

MWLD GC 1.3.2 reproduced all three distances. The [display code](../src/C3/geoPalette/DisplayObject.c) takes a three-bit texture map index for both arrays. The [movie transfers](../src/static/movie_stream.c) use indices 0 and 1 in each direction, and [skinning](../src/C3/SKNControl.c) alternates two sets of accumulation pointers. Keeping the additional storage inside the first object preserves the offsets under `-common off`. Separate unreferenced reservations were stripped in the main executable link.

The 0x27D8 bytes between the task queue and the frusta hold 510 [sprite vertices](../include/static/sprt.h) of 0x14 bytes each. This capacity is inferred from the available space. The draw routine takes a variable count.

## Challenge scene and sound

The [Challenge scene](../include/challenge/scene.h) starts at 0x472B4. The scene setup clears 0x240 bytes. Four draw records of 0x6C bytes start at 0x5C and end where the display list begins at 0x20C. The viewer tests the signed byte at 0x239. Starting a new object at 0x472B4 adds four bytes of section alignment and shifts all subsequent addresses. The scene and selection records therefore follow the last local variables in [rigid_body_test.c](../src/challenge/rigid_body_test.c).

[work.c](../src/challenge/work.c) starts on the next suitable boundary at 0x47698. Its [sound records](../include/challenge/sound.h) include listener and emitter parameters, a MusyX listener and emitter, and the sound menu. [The two animation lookups](../src/challenge/anim_clip_slots.c) have strides of 0x20 and 0x8. A test link with 85 animation records and five clips places the clips at the exact offset used by the original. The number of slots used in play remains unknown.

The common symbol test reproduces 0x10 extra bytes after the selection at 0x47674 and 0x28 after the animation records at 0x4BC30. Three ranges starting at 0x474F4, 0x476A8 and 0x49AC8 still have no identified use. The original grouping of common symbols is uncertain. The rebuilt module reproduces the offsets of every referenced record and ends at 0x4C720.

## Pause menu, lighting and sprite storage

The test link described under [menu work area](#menu-work-area) also reproduces the following main executable offsets. The table gives the size of each first symbol before and after linking the listed groups with common symbols enabled.

| First record                                                            | Following records in address order                                                                                                                                         | Before | After   |
| ----------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------ | ------- |
| [Pause state](../src/static/pause_menu.c) and 16 bytes of unknown use   | [Team setup](../src/static/team_setup.c), [player statistics](../src/static/player_stats.c), [roster](../src/static/roster.c) and [save state](../src/static/save_state.c) | 0xCFB8 | 0x24C98 |
| [Four lights](../src/static/model_work.c) and four bytes of unknown use | 13 actor backups and model state                                                                                                                                           | 0x44   | 0x51E4  |
| [864 sprite slots](../src/static/spani_work.c)                          | 864 sprite objects and 20 animation files                                                                                                                                  | 0x1B00 | 0x2A7B0 |

For the pause test, use the 16 definitions from the four files in reverse file order, followed by a struct containing `PauseState` and the unidentified bytes. Omitting the 16 bytes produces a distance of 0x24C88 to the stream table. Including them reproduces all 16 offsets through the mission tracker. The lighting test similarly gives 0x51E0 without the four bytes. These tests support the grouping but cannot determine which object owned the extra bytes. The current build reserves the inferred linker excess only under MWCC. Keep these reservations out of portable state snapshots.

## Message windows

The memory card UI and the menus use [the same message layout](../include/static/message_box.h) for the window at 0x803C50E8. The menus also supply their own window to `OpenMessageBox`. With common allocation enabled, a 0x5C-byte window and a 0x24-byte [menu record](../include/menus/message_state.h) give the first symbol a linked size of 0x80. This reproduces the gap from 0x33FB4C to 0x33FBCC. The analogous texture and palette test produces 0x2C from a 0x20-byte texture and a 0xC-byte palette, matching the distance from 0x803C50B0 to 0x803C50DC.

## Menu sound, lineups and animations

Three more tests with common symbols enabled reproduce the distances between the menu REL's globals. Each row gives the records in address order. Declare them in reverse order for the test link.

| First record                      | Other records in the test                                                           | Original size | Linked size |
| --------------------------------- | ----------------------------------------------------------------------------------- | ------------- | ----------- |
| Four song numbers at 0xD958       | Four sequence IDs and a file list pointer                                           | 0x8           | 0x1C        |
| Two nine-player lineups at 0xDCE8 | 18 character records, four unknown bytes and the menu cursors                       | 0x48          | 0xBE4       |
| Scene pointer at 0x340140         | Animation pointer and 0x74-byte [animation table](../include/menus/scene_storage.h) | 0x4           | 0x7C        |

Omitting the four bytes at 0xF40C puts the first lineup record and its copy of the following allocation four bytes closer together. The original grouping is uncertain. The [storage definitions](../src/menus/work.c) reproduce the known addresses, keeping inferred linker excess under `__MWERKS__`. The ranges starting at 0xB648, 0xD988, 0xF4D0, 0x33FBF8, 0x340108 and 0x340250 have no identified use. In particular, only the first 0x68 bytes of the 0xC4C-byte space at 0xF468 are described by the shared [lineup state](../include/menus/lineup_state.h).
