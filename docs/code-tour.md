# A tour of the code

For a C programmer who sees this project for the first time. Each section names the files that
show what it says; paths are those of the European version (EUR). The names are this project's
reading of the machine code: a match proves the bytes, not the names. `func_…` and `data_…` stand
for things whose purpose is not known, `unk…` for unknown members.

## How the program starts

1. [`Entry`](../src/main/Entry.c) is the first code. It sets up the stacks, unpacks the program,
   clears the variables, runs the constructors of main and jumps to `main`.
2. [`main`](../src/main/main.c) has two lines: `Main_Init` and `Main_RunLoop`.
3. [`Main_Init`](../src/main/Main_Init.c) starts the hardware, the libraries, the heap, the sound and
   the saved game. It also stores the function that the loop calls each frame: `Scene_Run`.
4. [`Main_RunLoop`](../src/main/Main_RunLoop.c) never ends.

One turn of the loop:

| Step | Function |
|---|---|
| Read keys and pen | `Keys_Update`, `Touch_Update` |
| Change overlays, if somebody asked for it | `Overlay_RunRequest` in [`Memory_Init.c`](../src/main/Memory_Init.c) |
| Local wireless | `Wireless_Update` in [`Wireless_OnSent.c`](../src/main/Wireless_OnSent.c) |
| Small jobs that run each frame | `Task_RunQueues` in [`Task_InitQueueHead.c`](../src/main/Task_InitQueueHead.c) |
| The present scene | `gSharedState.scene` |
| Sound | `Sound_UpdatePlaybackThunk` |
| Read a waiting file | `LoadQueue_Run` |
| Sleep until the screens have been drawn | `OS_SleepThread`; [`VBlank_HandleInterrupt`](../src/main/VBlank_HandleInterrupt.c) wakes it |
| Copy textures and palettes to video memory | `TextureVram_ProcessUpload`, `Object3d_UploadAdjustedPalette` |

Two variables are used nearly everywhere:

- `gSharedState` holds what the scenes tell each other, such as the mode, the result of the last
  scene and the two sides of the next duel: [`shared_scene.h`](../include/game/shared_scene.h).
- `gSave` is the saved game as it lies in memory: [`save.h`](../include/game/save.h).

## Scenes

A scene is a function that runs once a frame and returns something other than 0 when it is over.

- [`gSceneTable`](../src/main/data/gSceneTable.c) lists the scenes, with their Japanese names and the
  overlays they need.
- `gSharedState.mode` is the number of the present scene.
  [`gSceneModeTargets`](../src/main/data/gSceneModeTargets.c) turns it into a place in the table.
- [`Scene_Run`](../src/main/Scene_Run.c) calls the scene. When that ends, a `switch` may choose what
  follows, and [`Scene_StartNext`](../src/main/Scene_StartNext.c) adds 1 to the mode and starts that one.
  This is why the code stores `7` or `Scene_Pop() - 1` to get to mode 8 or back to the caller.
- [`Scene_Push`](../src/main/Scene_Push.c) and [`Scene_Pop`](../src/main/Scene_Pop.c) remember where to
  return to. The stack is part of the saved game.

After the start the mode is 0, which ends at once. Mode 1 is the logos, mode 2 the title screen.

Many scenes are a list of steps. [`Ov020_RunQuizScene`](../src/overlay020/Ov020_RunQuizScene.c) is the
pattern: it calls the present step of [`gOv020_QuizSteps`](../src/overlay020/gOv020_QuizSteps.c) and goes
on to the next one when that returns 1.

## Overlays

Main is always in memory. The 24 overlays are loaded when a scene needs them. Several use the same
addresses, so one address can mean a different function in each overlay.

- `Overlay_Request` only notes one or two overlays, and if wanted a function to run afterwards. The
  main loop does the change at the start of its next turn: [`Memory_Init.c`](../src/main/Memory_Init.c).
- [`Overlay_LoadAndStart`](../src/main/Overlay_LoadAndStart.c) reads the overlay from the cartridge;
  [`FS_StartOverlay`](../src/main/FS_StartOverlay.legacy.c) unpacks it and runs its constructors. Those are the
  `sinit_…` files.
- The numbers passed to `Overlay_Request` are places in
  [`gOverlayTable_Id`](../src/main/data/gOverlayTable_Id.c). Places 0 and 1 stand for overlays 1 and 0; all
  others are equal.
- Overlay 0 is the base of the story scenes and overlay 5 holds screen parts that others share.

[What each part of the game does](overlays.md) lists all overlays, all scenes and the address ranges
of main.

## Where each subject lives

Names begin with their subject: `Card_GetAttack` in main, `Ov008_DrawPackList` in overlay 8. So a search
for a prefix, such as `git grep "Card_Is"`, finds a whole subject.

| Subject | Main | Overlays | Headers to open |
|---|---|---|---|
| Cards | `Card_`, `CardData_`, `CardText_` | 6: lists of cards | [`card_data.h`](../include/game/card_data.h), [`card_ids.h`](../include/game/card_ids.h), [`card_properties.h`](../include/game/card_properties.h) |
| Decks and recipes | `Deck_`, `Recipe_` | 6: deck building | [`deck.h`](../include/game/deck.h), [`deck_cards.h`](../include/game/deck_cards.h) |
| Duel | `Duel_` prepares it | 2: the duel; 3: who begins | [`ov002_duel.h`](../include/game/ov002_duel.h), [`ov002_command_ids.h`](../include/game/ov002_command_ids.h) |
| Story | `Story_`, `StoryEvent_`, `SysWork_`, `Duelist_` | 0: scripts; 11: map; 12: room; 13: academy | [`story_chapters.h`](../include/game/story_chapters.h), [`system_work.h`](../include/game/system_work.h), [`ov000_story.h`](../include/game/ov000_story.h) |
| Packs | `PackShop_`, `Pack_`, `PackText_`, `Store_` | 8: the shop | [`shop_stock.h`](../include/game/shop_stock.h), [`ov008_core.h`](../include/game/ov008_core.h) |
| Duel puzzles | `Puzzle_` | 10: the menu; 2 plays them | [`ov010_puzzles.h`](../include/game/ov010_puzzles.h) |
| Saving | `Save_` | | [`save.h`](../include/game/save.h), [`save_io.h`](../include/game/save_io.h) |
| Text | `Text_`, `GameText_` | | [`text.h`](../include/game/text.h), [`font_drawing.h`](../include/game/font_drawing.h) |
| Sound | `Sound_` | | [`sound_state.h`](../include/game/sound_state.h), [`sound.h`](../include/game/sound.h) |
| Graphics | `GraphicsLoad_`, `SpriteList_`, `Object3d_`, `TextureVram_`, `Script_` | | [`scene2d.h`](../include/game/scene2d.h), [`object3d.h`](../include/game/object3d.h), [`script_player.h`](../include/game/script_player.h) |
| Wireless and online play | `Link_`, `Wireless_`, `Wifi_` | 4: the screens; 16: friends; 23: a new name | [`wireless.h`](../include/game/wireless.h), [`wifi_session.h`](../include/game/wifi_session.h) |

### Cards

A card has a number, such as `0x12f8`. [`card_ids.h`](../include/game/card_ids.h) gives the numbers their
English names. [`CardData_Load`](../src/main/CardData_Load.c) loads the card tables: properties,
names and texts. Rules that depend on single cards, such as `Card_IsToon`, compare card numbers in
code. What a card does in a duel is in overlay 2.

### The duel

[`Duel_RunScene`](../src/main/Duel_RunScene.c) prepares the decks, requests overlay 3 if it is open who
begins, then overlay 2, then counts the result. In a match it lets the player change the deck and
starts the next game. [`Ov002_RunDuelScene`](../src/overlay002/Ov002_RunDuelScene.c) is the scene itself.
[How a duel runs](duel.md) follows a turn, the card effects, the command queue and the computer's
choices.

### Story

- [`StoryEvent_Prepare`](../src/main/StoryEvent_Prepare.c) works out what happens next.
  [`Story_DispatchChapter`](../src/main/Story_DispatchChapter.c) calls the function of the present chapter,
  `Story_HandleChapter1` to `Story_HandleChapter45`.
- The scenes are scripts in files of the game. Overlay 0 runs them:
  [`Ov000_StepScript`](../src/overlay000/Ov000_StepScript.c) has the names of the commands as the game spells
  them, and [`gOv000_Commands`](../src/overlay000/gOv000_Commands.c) the function of each.
- `SysWork_` functions read and change the saved state of the story: day, time, place, next scene.
- [`Scene_FollowStoryFromMapOrRoom`](../src/main/Scene_FollowStoryFromMapOrRoom.c) turns that into a scene.

### Packs and puzzles

- [`PackShop_GetPacksOnSale`](../src/main/PackShop_GetPacksOnSale.c) decides by school level, chapter and ships
  which packs are on sale. [`gOv008_PackShopSteps`](../src/overlay008/gOv008_PackShopSteps.c) lists the steps of
  the shop.
- [`ov010_puzzle_scene.cpp`](../src/overlay010/ov010_puzzle_scene.cpp) is the menu of the duel puzzles.
  [`Duel_SetUpPuzzle`](../src/main/Duel_SetUpPuzzle.c) prepares one, and
  [`Ov002_StartDuelScene`](../src/overlay002/Ov002_StartDuelScene.c) loads its file.

### Saving

[`Save_Write`](../src/main/Save_Write.c) packs `gSave`, adds a checksum and writes it twice, into the next
two slots of the backup memory. [`Save_Read`](../src/main/Save_Read.c) takes the newest slot and goes back
to older ones if its checksum is wrong. `Save_WriteRecipe` and `Save_WriteFriends` write those parts.

### Text

[`GameText_Get`](../src/main/GameText_Get.c) returns a text by its number, in the language of the saved
game. `File_Load` in [`Memory_Init.c`](../src/main/Memory_Init.c) puts the letter of the language into a path
that has the marker for it. The `Text_` functions draw: [`Text_LoadFonts`](../src/main/Text_LoadFonts.c) loads the
fonts, and [`Text_Layout`](../src/main/Text_Layout.c) places the letters of a string, one byte each or of
mixed width.

### Sound

[`Sound_Start`](../src/main/Sound_Start.c) opens the sound at start-up. The game then calls
[`Sound_PlayMusic`](../src/main/Sound_PlayMusic.c) and [`Sound_PlayEffect`](../src/main/Sound_PlayEffect.c) with a
number. Below them stand the library's `NNS_Snd…` functions and the commands to the other processor, `SND_…`.

### Graphics

- **2D.** [`GraphicsLoad_Run`](../src/main/GraphicsLoad_Run.c) copies palettes, backgrounds and sprites of a
  file to video memory. Sprites of a frame are collected with `SpriteList_Add…` and sent with
  [`SpriteList_Send`](../src/main/SpriteList_Send.c).
- **3D.** `Object3d_Create`, [`Object3d_Update`](../src/main/Object3d_Update.c) and
  [`Object3d_Draw`](../src/main/Object3d_Draw.c).
- **Effects.** `Script_` functions run command lists for pictures, cameras and models, not the story.
- A name with `REG_` is a hardware register, `REG_DB_` one of the second 2D engine.

### Wireless and online play

Two ways lead to the other console, and `Link_` hides which one it is:
[`Link_GetKind`](../src/main/Link_GetKind.c) gives 1 for local wireless and 2 for Nintendo Wi-Fi Connection.
[`Link_Send`](../src/main/Link_Send.c) shows the fork.

| Layer | Local wireless | Online |
|---|---|---|
| The game's own | `Wireless_` in [`Wireless_OnSent.c`](../src/main/Wireless_OnSent.c) | `Wifi_`, see [`wifi_session.h`](../include/game/wifi_session.h) |
| Helper or service | `Wh_` in [`Wh_GetErrorName.c`](../src/main/Wh_GetErrorName.c) | `Dwc_` and its parts, then `Gt2_`, `Gp_`, `Gs…_` |
| Network | | `SOC_`, `SOCL_`, `CPS_`, `WCM_` |
| Radio | `WM_` | `WM_` |

## What the library prefixes mean

Much of main is not the game but the libraries it was built with. A small `i` after the prefix
(`PMi_`, `NNSi_`) is mostly an inner function of that library. A prefix in mixed case, such as `Os_`, `Snd_`,
`Fs_` or `Dwc_`, is often a name that this project gave to a function of the same library.
[`library-names.tsv`](ledger/library-names.tsv) has the evidence for imported names and the ones that
were refused.

| Prefix | Subject | Header |
|---|---|---|
| `OS_` | Threads, mutexes, messages, interrupts, alarms | [`nitro/os_sync.h`](../libs/nitro/include/nitro/os_sync.h), [`nitro/os_irq.h`](../libs/nitro/include/nitro/os_irq.h) |
| `MI_`; `DC_`, `IC_` | Copying and clearing memory, DMA; data and instruction cache | [`nitro/mi.h`](../libs/nitro/include/nitro/mi.h), [`nitro/mi_dma.h`](../libs/nitro/include/nitro/mi_dma.h), [`nitro/os_cache.h`](../libs/nitro/include/nitro/os_cache.h) |
| `FX_`, `MTX_`, `VEC_` | Fixed-point numbers, matrices, vectors | [`nitro/fx.h`](../libs/nitro/include/nitro/fx.h), [`nitro/fx_mtx.h`](../libs/nitro/include/nitro/fx_mtx.h), [`nitro/vec.h`](../libs/nitro/include/nitro/vec.h) |
| `GX_`, `GXS_`, `G2_`, `G3_` | Display modes, video memory, 2D and 3D hardware | [`nitro/gx.h`](../libs/nitro/include/nitro/gx.h), [`nitro/g2.h`](../libs/nitro/include/nitro/g2.h), [`nitro/g3.h`](../libs/nitro/include/nitro/g3.h) |
| `FS_`, `CARD_`, `CTRDG_` | Files; the game card and its backup memory; the slot for Game Boy Advance cartridges | [`file_system.h`](../include/game/file_system.h), [`card_service.h`](../include/game/card_service.h), [`cartridge_slot.h`](../include/game/cartridge_slot.h) |
| `PXI_`, `SND_` | Messages to the other processor; sound commands for it | [`nitro/pxi.h`](../libs/nitro/include/nitro/pxi.h), [`nitro/snd.h`](../libs/nitro/include/nitro/snd.h) |
| `TP_`, `RTC_`, `PM_` | Touch panel, clock, power | [`touch_panel.h`](../include/game/touch_panel.h), [`nitro/rtc.h`](../libs/nitro/include/nitro/rtc.h), [`power.h`](../include/game/power.h) |
| `NNS_Fnd` | Lists and heaps | [`nnsys/fnd.h`](../libs/nitro/include/nnsys/fnd.h) |
| `NNS_G2d`, `NNS_G3d`, `NNS_Gfd` | Sprites and fonts, models, texture memory | [`nnsys/g2d.h`](../libs/nitro/include/nnsys/g2d.h), [`nnsys/g3d_glb.h`](../libs/nitro/include/nnsys/g3d_glb.h), [`nnsys/gfd.h`](../libs/nitro/include/nnsys/gfd.h) |
| `NNS_Snd` | Sound archive, players, streams | [`nnsys/snd_arc.h`](../libs/nitro/include/nnsys/snd_arc.h) |
| `WM_` | The radio | [`wireless_library.h`](../include/game/wireless_library.h) |
| `Mb_` | Download play: sends a program to other consoles | [`download_play.h`](../include/game/download_play.h) |
| `WCM_` | Connection to an access point | [`nitro/wcm.h`](../libs/nitro/include/nitro/wcm.h) |
| `CPS_` | TCP, UDP, IP and SSL | [`cps.h`](../include/game/cps.h) |
| `SOC_`, `SOCL_` | Sockets, DNS and DHCP | [`sockets.h`](../include/game/sockets.h) |
| `DGT_` | MD5 and SHA-1 | [`digest_state.h`](../include/game/digest_state.h) |
| `Dwc_`, `DWC_` | Online session | [`dwc_session.h`](../include/game/dwc_session.h) |
| `DwcAp_`, `DwcHttp_`, `DwcAuth_` | Access points, HTTP, login | [`dwc_ap.h`](../include/game/dwc_ap.h), [`dwc_http.h`](../include/game/dwc_http.h) |
| `DwcMatch_`, `DwcFriends_`, `DwcData_` | Finding players, friends, data between players | [`dwc_match.h`](../include/game/dwc_match.h), [`dwc_friends.h`](../include/game/dwc_friends.h), [`dwc_data.h`](../include/game/dwc_data.h) |
| `Gp_`, `Gpi_` | Buddy service, with `DArray_` and `GsHash_` | [`buddy_service.h`](../include/game/buddy_service.h) |
| `Gt2_`, `GsNat_`, `GsReport_`, `GsQuery_`, `GsData_` | Connections between consoles and questions to the servers | [`datagrams.h`](../include/game/datagrams.h) |
| `GsBrowser_`, `GsServerList_`, `GsServer_` | List of game servers | [`server_browser.h`](../include/game/server_browser.h) |
| `Runtime_`, `__…`, `_dadd` and the like | C library and arithmetic | [`runtime_string.h`](../include/game/runtime_string.h), [`runtime_math.h`](../include/game/runtime_math.h) |

## How the folders fit together

| Folder | What it holds |
|---|---|
| `src/main/` | The part that is always in memory: the game's own code and nearly all library code. Mostly one function per file, named after it |
| `src/main/itcm/`, `libs/dtcm/` | Code and variables in the processor's fast memory |
| `src/overlay000/` to `src/overlay023/` | One folder per overlay. `ovNNN_subject.c` holds several functions of one subject |
| `data/`, `bss/` in these | Tables and texts; variables without a starting value. Some of both stand beside the code instead |
| `include/game/` | The game's types and declarations, one subject per header; `ovNNN_…` belongs to an overlay. [`prototypes.h`](../include/game/prototypes.h) has declarations from many subjects |
| `libs/` | Library headers, included as `<nitro/…>`, `<nnsys/…>` and `<runtime/…>`, and some small functions |
| `config/<region>/` | What ties names and files to addresses |

The files of `config/eur/arm9/`, and of `overlays/ovNNN/` in it:

- `symbols.txt`: name, kind, size and address of each function and variable.
- `delinks.txt`: which source file covers which addresses.
- `relocs.txt`: which place in the original refers to which address.

Endings such as `.legacy.c` choose the [compiler version](../BUILD.md#toolchain); `.s` files and `asm` functions are assembly.

## Europe, USA and Japan

The three versions are built from three sets of files:

- EUR: `src/main/` and `src/overlayNNN/`.
- USA and JPN: `src/usa/` and `src/jpn/`, with the same folders in them.
- All three: `libs/` and `include/game/`. Where a header names something that a region calls
  differently, that region has its own copy, in `src/usa/game/` or `src/jpn/game/`.

`_is_region_source_excluded` in [`tools/configure.py`](../tools/configure.py) is this rule. EUR is the
source: [`tools/region_sync.py`](../tools/region_sync.py) carries changes to the other two, so edit the
EUR file, not its copy. Addresses differ between the versions, and some USA and JPN files still have an
address for a name.

## A good order to read in

1. The start, the loop and the scenes: the files named in the first two sections.
2. [`ov020_quiz.c`](../src/overlay020/ov020_quiz.c): a whole screen in one file.
3. [`shared_scene.h`](../include/game/shared_scene.h) and [`save.h`](../include/game/save.h).
4. [`Memory_Init.c`](../src/main/Memory_Init.c): overlays and files.
5. A subject you know from playing, such as the shop or the map ([`ov011_scene.c`](../src/overlay011/ov011_scene.c)).
6. [How a duel runs](duel.md), with its files beside it.
7. The libraries only when a call leads there.

Before a change, read [BUILD.md](../BUILD.md#changing-the-code) and the [source style](source-style.md).
