# What each part of the game does

Addresses are EUR. **Certain** = the game's own scene name, or its code, agrees with the files or texts it uses. **Likely** = one kind of evidence only.

- [A tour of the code](code-tour.md) explains scenes and overlays for a first reading.
- [How a duel runs](duel.md) follows a turn, card effects, commands and computer choices in overlay 2.
- [Faults in the original game](original-bugs.md) covers the reported faults and what the code proves about each.

## How a scene starts

Main holds a table of 44 scenes, `gSceneTable` at `0x020c4204`, listed at the end: {function, slot, second slot, Japanese name}. USA and JPN have the same table at `0x020c4124`, so the overlay numbers mean the same there.

- **Mode number.** The scene runner `Scene_Run` keeps the current mode in `gSharedState.mode`. Code usually requests a scene by writing the odd number before it; `Scene_StartNext` adds 1, and `Scene_RequestByMode` looks up the scene for that number in `gSceneModeTargets`.
- **Slots are not overlay numbers.** The list `gOverlayTable_Id` at `0x020c3e84` turns them round: slot 0 is overlay 1 and slot 1 is overlay 0. All others are equal. So "Map" {11, 1} loads overlays 11 and 0.
- **Loading.** `Overlay_Request` requests one or two overlays; `Overlay_LoadRequested` unloads the old ones and loads the new ones.

Overlays share memory, so only one per address can be loaded:

| Load address | Overlays |
|---|---|
| `021aa4a0` | 0, 2, 5, 8, 9, 18, 20, 21, 22 |
| `021c9d60`, where 0 ends | 1, 3, 4, 11, 12, 13, each loaded together with 0 |
| `021b2280`, where 5 ends | 6, 7, 10, 14, 15, 16, 17, 19, 23, each loaded together with 5 |

## Overlays

The entry is the address and name of the function that main or another overlay starts.

| Ov | What it is | Entry | Evidence | Sure |
|---|---|---|---|---|
| 0 | Story base: event scripts, portraits, backgrounds, menus | none; called by main and 1, 4, 11, 12, 13 | 53 script commands (`DrawText`, `PlayBGM`, `SaveGame`); `/BSC/U%02d_S%04d_%s.bysc`; `bustup/` | certain |
| 1 | Logo screens at start-up | `021ca2f8` `Ov001_RunLogoScene` | Scene "Logo"; `/logo/nintendo`, `konamilogo256` | certain |
| 2 | The duel | `0229ad88` `Ov002_RunDuelScene` | Requested by scene "Duel" (`Duel_RunScene`); over 100 paths under `/duel2d/` or `/Duel2D/` | certain |
| 3 | Decides who goes first, before a duel | `021ca1fc` `Ov003_RunJankenScene` | The duel scene requests it while the turn order is open, and it sets it; `/Janken/Coin_Obj` (janken = rock-paper-scissors), `SenkouBar` (first turn) | certain |
| 4 | Wireless play and trading, Wi-Fi connection, Nintendo's Wi-Fi settings | `021cb518` `Ov004_RunWirelessScene`, `021d6ed0` `Ov004_RunWifiScene`, `021dba08` `Ov004_RunWifiSettingsScene` | Scenes "Wireless communication", "Wi-Fi connection", "Wi-Fi settings"; `/WiFi/`, `dwc:/` | certain |
| 5 | Shared screen parts: name keyboard, scrolling list, dialogs | none; called by eight overlays | Texts "Enter your name.", "Enter Deck name."; `/Name/`, `/Bin/BW_Text` (banned words) | certain |
| 6 | Deck building, side deck, trade choice, recipes, card and limit lists; saving after the ending | eight scenes, in the scene table below; from overlay 4: `021b22c8` `Ov006_RunWifiDeckEditScene`, `021b3fd8` `Ov006_RunSendRecipeScene`, `021b4048` `Ov006_RunReceiveRecipeScene` | Eight scene names; texts "Deck Menu", "My Recipe"; `/trunk/` | certain |
| 7 | Viewer for monster attack effects, apparently for testing | `021b2280` `Ov007_RunEffectViewerScene` | Scene "Attack effect"; Japanese-only text "A attack! B end" | certain; "testing" likely |
| 8 | Buying card packs | `021aafa4` `Ov008_RunPackShopScene` | Scene "Pack purchase"; `/Getpack/`, `/Pack/` | certain |
| 9 | Card passwords | `021ad7d4` `Ov009_RunPasswordScene` | Scene "Password"; `/Password/` | certain |
| 10 | Tutorial texts and duel puzzles | `021b4014` `Ov010_RunTutorialScene`, `021b4028` `Ov010_RunPuzzleScene` | Scenes "Tutorial", "Duel puzzle"; `/DataRoom/TUTO_Text` | certain |
| 11 | Island map | `021d0afc` `Ov011_RunMapScene`, `021d0b4c` `Ov011_RunScriptScene` | Scenes "Map", "Script"; five area maps, `map/Radar_Obj` | certain |
| 12 | The player's room | `021cc01c` `Ov012_RunRoomScene` | Scene "ROOM"; "This is your room."; `MyRoom/` | certain |
| 13 | Duel Academy: choice of place | `021cb700` `Ov013_RunAcademyScene` | Scene "Academia"; "This is Duel Academy campus." | certain |
| 14 | Character creation: name, face, hair | `021b26ec` `Ov014_RunCharaMakeScene` | Scene "Character creation"; `/CharaMake/` | certain |
| 15 | Mail | `021b5a14` `Ov015_RunMailScene`; `021b5a64` `Ov015_RunSendMailScene` only returns 0 | Scenes "Mail", "Send mail"; `/Mail/Mail_Text` | certain |
| 16 | Friend menu: friend codes and roster | `021b2824` `Ov016_RunFriendMenuScene` | Scene "Friend menu"; its texts; `/FriendMenu/` | certain |
| 17 | Closet and player status | `021b2c8c` `Ov017_RunClosetScene` | Scene "Closet"; "Status", "School Lv."; `/Closet/` | certain |
| 18 | Title screen; also deletes save data | `021ace14` `Ov018_RunTitleScene` | Scene "Title"; `/Title/`; "Are you sure you want to delete all saved data" | certain |
| 19 | Duelist list | `021b26d0` `Ov019_RunDuelistListScene` | Scene "Duelist list"; "Duelist Info"; `Senseki` (record) pictures | certain |
| 20 | Quiz, the promotion exam | `021ada1c` `Ov020_RunQuizScene`; `021ada6c` `Ov020_RunQuizCheckScene` only returns 1 | Scene "Promotion exam"; `/Quiz/QUIZ_Exam`, `QUIZ_True`, `QUIZ_False` | certain |
| 21 | Credits, with a game of matching pairs of cards beside them | `021aa4a0` `Ov021_RunCreditsScene` | Scene "Credits"; "Producer:", staff names; "SCORE" counts the pairs found | certain |
| 22 | Game over | `021ab460` `Ov022_RunGameOverScene` | Scene "Game over"; `/Gameover/` | certain |
| 23 | Asks the player for a new name when the Wi-Fi service refuses the old one, then returns to the Wi-Fi connection | `021b2314` `Ov023_RunNameEntryScene` | Overlay 4 requests it after such a refusal; its three functions clear the name, open overlay 5's keyboard and request overlay 4 | certain |

## Main

A range runs from its first to its last function. The compiler helps to place borders: 2.0 for the game, `.legacy_sp3` mostly for Nintendo's add-on libraries, `.legacy` for the base SDK.

| Range | What it is | Evidence | Sure |
|---|---|---|---|
| `02000086` to `0200078a` | BIOS calls | Named functions | certain |
| `02000c34` to `02001540` | `main`, scene table and scene runner | Reads the scene table | certain |
| `020018d4` to `02005554` | Text drawing | Loads `/font/`, `/LCFont/`; overlays draw through it | certain |
| `020055b4` to `02005e20` | Typed text, keys, VBlank callbacks, sorted arrays, sprite lists | Function names in `symbols.txt` | likely |
| `02005ee0` to `02006264` | Touch input | Reads the SDK's touch channel | likely |
| `02006394` to `020071c4` | Start-up, main loop, memory, file and overlay loading | Calls `FS_Init`; swaps overlays | certain |
| `02007230` to `0200962c` | Saving: game, recipes, friends | Used by scenes "Save" and "Load"; marks `YuGiOhSS`, `YGDT`, `YGRC`, `YGFR`, checksum | certain |
| `0200974c` to `0200a9f4` | Whether the game was cleared, player titles, packs on sale, mail, tutorials, puzzles; start, stop and update of the sound | Function names in `symbols.txt` | likely |
| `0200aa00` to `0200ac3c` | Small scenes without an overlay | Scene table | certain; that many are test tools, likely |
| `0200ac44` to `020116ec` | 3D effect engine | 3D registers; used by effect loader `Script_LoadModel` (`ARC:/%s`) | likely |
| `0201174c` to `020138b8` | Duel set-up: opponents, decks, puzzles, duel test menu | `deck/*.ydc`, `puzzle/*.ydq`; scene "Duel" | certain |
| `0201397c` to `0201c6a0` | Story progress and choice of the next event | `Story_DispatchChapter` picks one of 45 handlers by the saved chapter, and picks again if the handler asks for it; script names `ACDM_…`, `SYSMSG_GOTO_SCHOOL`; called by 11, 12, 13 | certain; likely for `02018a2c` to `0201a5c0`, game state that other screens read too |
| `0201c99c` to `0201d428` | Local wireless, the game's side | Runs the manager below; `WH_SYSSTATE_…` | certain |
| `0201d47c` to `0201f090` | Loading pictures into video memory | Blocks `PALT`, `BGDT`, `OBJD`; used by 21 overlays | certain |
| `0201f0f4` to `02020d00` | Local wireless manager | Messages `WH_StateInStartParent…` | certain |
| `02021064` to `0202acec` | Display of cards, 3D monsters and effects | Loads `/card128/`, `/monmini/`; used by 2, 4, 6, 7, 8, 9, 21 | likely |
| `0202adf8` to `0202c6ac` | Card data, game text, pack text | `CARD_Prop`, `GAME_Text`, `PACK_Name`; game text is `GameText_Get` | certain |
| `0202c730` to `0202d9f8` | Card information panel | "ATK/%4d", `/Duel2D/attr16_%s` | certain |
| `0202de9c` to `0202e340` | Frame, equal names and kind of a card | Function names in `symbols.txt` | likely |
| `0202e358` to `02031838` | Tests by card number, nearly all for the duel | Lists of card numbers | certain |
| `020318a4` to `02034754` | The game's side of Wi-Fi play | `yugiohgx2ds`; called by overlay 4 | certain |
| `02034784` to `020349ec` | One layer over local and Wi-Fi play | `Link_GetKind` returns 1 or 2 for the kind and 0 for anything else, the others pass calls on; used by 2, 3, 4, 5, 6 | certain |
| `02034a84` to `0203c70c` | Sound | Opens the three `.sdat` files | certain; end likely |
| `0203c730` to `0206ba4c` | Nintendo Wi-Fi (DWC) with GameSpy | `nas.nintendowifi.net`; `darray.c`, `gpi*.c`, `gt2*.c`, `sb_*.c` | certain; start likely |
| `0206bab0` to `0207cfbc` | Network stack with encryption | `NintendoDS` host name, `CLNT`/`SRVR`, MD5 or SHA-1 constants | likely |
| `0207cfc8` to `0208b0d0` | NitroSystem: lists, heaps, archives, 2D, fonts, 3D files, sound player | Marks `EXPH`, `NARC`, `ABNK`, `CEBK`, `NFTR`, `BMD0` | certain; sound likely |
| `0208b0f0` to `020a6afc` | NitroSDK: maths, graphics, OS, memory, sound, files, touch, power, clock, card, wireless, cartridge | Named functions, hardware registers, message channels | certain as a whole |
| `020a6b30` to `020b42f4` | C library and arithmetic | "Assertion (%s) failed", number printing, `_dadd` and so on | certain |

## Not known

- Whether players can reach overlay 7 (mode 40). No code found writes 39 or 40 as a constant. The script command `SetNextMode` stores a number. `Scene_FollowStoryFromMapOrRoom` and `Scene_FollowStoryFromAcademy` turn 1 to 10 into a scene, and neither names mode 40. Computed values, such as the return to an earlier scene, were not ruled out.
- 15 scenes have no mode number, so the runner cannot start them by number. Whether they are all test tools is not proven.
- Main in the short gaps between the ranges above.

## Scene table

In the order of the table. "-" = no mode number.

| Mode | Japanese | English | Function | Loads |
|---|---|---|---|---|
| - | ゲーム | Game | `02001540` `Scene_Run` | main |
| - | ゲームリセット | Game reset | `0200ac2c` `Scene_RunGameReset` | main |
| 22 | ワイヤレス通信 | Wireless communication | `021cb518` `Ov004_RunWirelessScene` | 0 + 4 |
| - | デュエル(Ｂ選択) | Duel (B selection) | `02012cc8` `Duel_RunSelectScene` | main |
| 52 | デュエル | Duel | `0201261c` `Duel_RunScene` | main |
| 10 | デッキ編成 | Deck construction | `021b2280` `Ov006_RunDeckEditScene` | 5 + 6 |
| - | サイド交換 | Side deck exchange | `021b2e58` `Ov006_RunSideExchangeScene` | 5 + 6 |
| 14 | トレード候補 | Trade candidates | `021b343c` `Ov006_RunTradeListScene` | 5 + 6 |
| 12 | デッキチューン | Deck tune | `021b3a1c` `Ov006_RunDeckTuneScene` | 5 + 6 |
| 16 | レシピビュー | Recipe view | `021b3f88` `Ov006_RunRecipeViewScene` | 5 + 6 |
| 18 | 制限リスト | Limit list (restricted cards) | `021b49b4` `Ov006_RunLimitListScene` | 5 + 6 |
| 20 | カードリスト | Card list | `021b4f20` `Ov006_RunCardListScene` | 5 + 6 |
| 1 | ロゴ | Logo | `021ca2f8` `Ov001_RunLogoScene` | 0 + 1 |
| - | サウンドテスト | Sound test (returns 1 only) | `0200aa00` `Scene_RunSoundTest` | main |
| 4 | マップ | Map | `021d0afc` `Ov011_RunMapScene` | 0 + 11 |
| 6 | ＲＯＯＭ | ROOM (the player's room) | `021cc01c` `Ov012_RunRoomScene` | 0 + 12 |
| 8 | アカデミア | Academia | `021cb700` `Ov013_RunAcademyScene` | 0 + 13 |
| - | スクリプト | Script | `021d0b4c` `Ov011_RunScriptScene` | 0 + 11 |
| 24 | パック購入 | Pack purchase | `021aafa4` `Ov008_RunPackShopScene` | 8 |
| 26 | チュートリアル | Tutorial | `021b4014` `Ov010_RunTutorialScene` | 5 + 10 |
| 28 | 詰めデュエル | Duel puzzle (tsume duel) | `021b4028` `Ov010_RunPuzzleScene` | 5 + 10 |
| 30 | メール | Mail | `021b5a14` `Ov015_RunMailScene` | 5 + 15 |
| - | メール送信 | Send mail (returns 0 only) | `021b5a64` `Ov015_RunSendMailScene` | 5 + 15 |
| 32 | パスワード | Password | `021ad7d4` `Ov009_RunPasswordScene` | 9 |
| 2 | タイトル | Title | `021ace14` `Ov018_RunTitleScene` | 18 |
| 34 | クレジット | Credits | `021aa4a0` `Ov021_RunCreditsScene` | 21 |
| 36 | ゲームオーバー | Game over | `021ab460` `Ov022_RunGameOverScene` | 22 |
| 50 | デュエリスト一覧 | Duelist list | `021b26d0` `Ov019_RunDuelistListScene` | 5 + 19 |
| 42 | キャラ作成 | Character creation | `021b26ec` `Ov014_RunCharaMakeScene` | 5 + 14 |
| 44 | 進級試験 | Promotion exam (the quiz) | `021ada1c` `Ov020_RunQuizScene` | 20 |
| - | 進級試験チェック | Promotion exam check (returns 1 only) | `021ada6c` `Ov020_RunQuizCheckScene` | 20 |
| 46 | 友達メニュー | Friend menu | `021b2824` `Ov016_RunFriendMenuScene` | 5 + 16 |
| 48 | クローゼット | Closet | `021b2c8c` `Ov017_RunClosetScene` | 5 + 17 |
| 40 | 攻撃エフェクト | Attack effect | `021b2280` `Ov007_RunEffectViewerScene` | 5 + 7 |
| 54 | Wi-Fi接続 | Wi-Fi connection | `021d6ed0` `Ov004_RunWifiScene` | 0 + 4 |
| 56 | Wi-Fi設定 | Wi-Fi settings | `021dba08` `Ov004_RunWifiSettingsScene` | 0 + 4 |
| - | 友達情報埋め | Fill in friend data (returns 1 only) | `0200ac3c` `Scene_RunFriendFill` | main |
| 38 | クリア時セーブ | Save on clearing the game | `021b5614` `Ov006_RunClearSaveScene` | 5 + 6 |
| - | セーブ初期化 | Save initialisation | `0200aae4` `Scene_RunSaveReset` | main |
| - | セーブ | Save | `0200ab6c` `Scene_RunSave` | main |
| - | ロード | Load | `0200ab28` `Scene_RunLoad` | main |
| - | 全カードゲット | Get all cards | `0200abb0` `Scene_RunGetAllCards` | main |
| - | カードフラグ | Card flags (returns 0 only) | `0200ac24` `Scene_RunCardFlags` | main |
| - | 言語切り替え | Language switch | `0200aa08` `Scene_RunLanguageSwitch` | main |
