# Readability: overlays 8 (buying card packs) and 12 (the player's room), EUR

Names, types, constants, comments and layout, after [`docs/source-style.md`](../source-style.md) and
the same way as [overlays 13 and 14](readability-ov013-014.md).

The scene table in main (0x020c4204) names the scenes パック購入 (buy packs) and ROOM. Overlay 8 runs
alone, overlay 12 on top of overlay 0.

- **Overlay 8:** the lower screen has three pages: the list of packs, the copies of one pack to be
  ordered one by one, and the packs that were bought with their five cards each. The upper screen
  shows the chosen pack, the text of a card, or the script of a pack that opens.
- **Overlay 12:** six objects to touch: the door, the duel disk (duelist menu), the chest (closet),
  the bed (save and sleep), the PDA and the computer. The scene leaves the choice for the next one.

No new line in `config/eur/proven_objects.txt` is needed. Two of its lines have the new names now
(`gOv008_Shop`, `gOv012_Room`); addresses and sizes are the same.

## Headers

- `ov008_core.h` and `ov012_core.h` have one state struct for each object and the declarations of
  their overlay. `src/overlay008/ov008_core.h`, `src/overlay012/ov012_core.h` and `ov012_state.h` are
  gone.
- `ov000_core.h` now declares what a scene on top of overlay 0 uses: fades, cameras, buttons, menus,
  the work of the game system and scripts. `ov013_core.h` has its own copy of most of that, because
  overlay 13 was not part of this batch. A later one can make it include `ov000_core.h`.
- `scene2d.h` has some more members: `part`, `music` and `lastMusic` in the shared state, the packs
  and the shop in the saved game (0x156c to 0x185e), the flags and the rest of a text, and `KEY_X`.

## Overlay 8

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov008_021aa4a0` | `Ov008_CountBits` | How many bits are set | sure |
| `func_ov008_021aa540` | `Ov008_GetOrderedCount` | How many copies of a pack the player has ordered | sure |
| `func_ov008_021aa578` | `Ov008_IsTouched` | Is the touched point in this rectangle? | sure |
| `func_ov008_021aa5d8` | `Ov008_FindPacksOnSale` | Stores func_020097f0: a bit for each kind of pack, by level and story | sure |
| `func_ov008_021aa5f0` | `Ov008_CountCollected` | Finds out how many percent of the cards of each pack the player has | sure |
| `func_ov008_021aa6a4` | `Ov008_LoadPacks` | Fills the rows with the packs on sale, from the saved game. Before that the stock goes down once each from 8 and from 11 of the 16 parts of the day, and on a new day the rarities are new | sure |
| `func_ov008_021aa900` | `Ov008_RemoveBoughtCopies` | Takes the copies that were bought out of the stock and forgets the orders | sure |
| `func_ov008_021aa94c` | `Ov008_InitPackShop` | First step, in two frames: loads the texts, the packs and the graphics of the upper screen, then sets the first page up | sure |
| `func_ov008_021aaab4` | `Ov008_UpdatePackShop` | Second step: one frame of the scene, by PackShop.step | sure |
| `func_ov008_021aae04` | `Ov008_FinishPackShop` | Last step: writes the packs into the saved game and frees everything | sure |
| `func_ov008_021aafa4` | `Ov008_RunPackShopScene` | Runs one step of the scene; returns 1 after the last one | sure |
| `func_ov008_021ab008` | `Ov008_PulseColours` | Colours that get lighter, up to white, and dark again in 64 frames | sure |
| `func_ov008_021ab120` | `Ov008_FreeSprites` | Frees one set of sprites. The second turn looks at the same set and does nothing: the original never frees SPRITES_RARITY | sure |
| `func_ov008_021ab164` | `Ov008_InitScreens` | Clears the video memory and sets both screens up: the 3D engine on the upper one, the shop on the lower one | sure |
| `func_ov008_021ab3ac` | `Ov008_LoadSprites` | Loads the two sets of sprites | sure |
| `func_ov008_021ab484` | `Ov008_AddSprites` | Adds the sprites of a cell to the lower screen: `cell` counts from the one that the animation shows | sure |
| `func_ov008_021ab508` | `Ov008_LoadGraphics` | Loads the backgrounds of the lower screen, the pictures for its sprites and the first packs | sure |
| `func_ov008_021aba3c` | `Ov008_DrawPackCursor` | The frame around a pack of 64 x 80 pixels at x, y: one large sprite and two under it | sure |
| `func_ov008_021abb08` | `Ov008_DrawSmallPackCursor` | The frame around a small pack at x, y | sure |
| `func_ov008_021abba0` | `Ov008_DrawCardCursor` | The frame around a small card at x, y | sure |
| `func_ov008_021abbf0` | `Ov008_DrawPoints` | Draws a number of points with the sign for them: x is that of the sign, on the right | sure |
| `func_ov008_021abcdc` | `Ov008_DrawFrame` | What all pages have: the buttons at the bottom, the player's points at the top, and outside the opening page the price of the chosen pack and that of everything ordered | sure |
| `func_ov008_021ac06c` | `Ov008_GetTouchedScroll` | The position from 0 to max that a point on the vertical scroll bar means | sure |
| `func_ov008_021ac0b8` | `Ov008_DrawScrollBar` | The vertical scroll bar with its two arrows; without `enabled` the knob is missing | sure |
| `func_ov008_021ac208` | `Ov008_UpdateInfoForPack` | Shows the pack under the cursor on the upper screen; Y or the sign at the top right turns the page of its text | sure |
| `func_ov008_021ac2ac` | `Ov008_InitPackList` | The list from the start, with the frame of the page and the window that makes sold-out packs darker | sure |
| `func_ov008_021ac35c` | `Ov008_LoadPackPicture` | Loads the picture of a pack to one of the LIST_SLOTS places | sure |
| `func_ov008_021ac430` | `Ov008_LoadPackPictures` | Loads the pictures of the packs on the screen and of one more on each side | sure |
| `func_ov008_021ac4d0` | `Ov008_LoadScrolledPacks` | After the list moved by `count` packs: loads the pictures that are new on that side | sure |
| `func_ov008_021ac590` | `Ov008_DrawListCursor` | The cursor around the pack in a column. Up to six columns share 240 pixels | sure |
| `func_ov008_021ac5d0` | `Ov008_DrawNewSign` | The sign on a new pack, in the player's language. It has another look for the newest packs | sure |
| `func_ov008_021ac658` | `Ov008_DrawOrderedCount` | Draws the number of ordered copies; x is that of the last digit | sure |
| `func_ov008_021ac718` | `Ov008_DrawStock` | Draws the number of copies in stock in its frame. LOOK is 0 for enough, 1 for few and 2 for none | sure |
| `func_ov008_021ac7f0` | `Ov008_DrawPacks` | The packs on the screen with the sign for new ones, the stock and the number of ordered copies | sure |
| `func_ov008_021aca14` | `Ov008_DrawListScrollBar` | The scroll bar under the packs with its two arrows. The knob is missing when all packs fit on the screen | sure |
| `func_ov008_021acb7c` | `Ov008_DrawPackList` | Draws the page. Two arrows at the sides blink as long as there are more packs there | sure |
| `func_ov008_021acd04` | `Ov008_ScrollPackList` | Moves the list to where the pen is on the scroll bar | sure |
| `func_ov008_021acdd0` | `Ov008_ChooseTouchedColumn` | Puts the cursor on the pack that is touched, or on the last one to the right of all | sure |
| `func_ov008_021aceac` | `Ov008_OrderAll` | Orders every copy of the pack under the cursor | sure |
| `func_ov008_021acfa0` | `Ov008_OrderNone` | Forgets the order for the pack under the cursor | sure |
| `func_ov008_021ad018` | `Ov008_TouchPackList` | What the pen does while it is down: the buttons, the scroll bar and the packs | sure |
| `func_ov008_021ad570` | `Ov008_UpdatePackList` | Reads the pen and the keys: left and right move the cursor, A opens the copies page, L orders all copies, R none, X buys and B leaves | sure |
| `func_ov008_021ada0c` | `Ov008_GetTotalPrice` | The price of all ordered copies. For the selected pack the marks of the copies page count | sure |
| `func_ov008_021ada90` | `Ov008_UpdateTotalPrice` | Stores Ov008_GetTotalPrice in the copies page | sure |
| `func_ov008_021adaa8` | `Ov008_InitCopiesPage` | Opens the page for the selected pack; the total price stays | sure |
| `func_ov008_021adbbc` | `Ov008_ScrollCopiesPage` | Moves the page to where the pen is on the scroll bar | sure |
| `func_ov008_021adc44` | `Ov008_TouchCopiesPage` | What the pen does while it is down: buttons, scroll bar, and the copies, which are ordered or not by touching them | sure |
| `func_ov008_021ae3a0` | `Ov008_DrawCopies` | Draws the copies, the cursor, and a tick on those that are ordered | sure |
| `func_ov008_021ae674` | `Ov008_DrawCopiesPage` | Draws the page and lets it scroll on | sure |
| `func_ov008_021ae70c` | `Ov008_UpdateCopiesPage` | Reads the pen and the keys: A orders a copy or not, L orders all, R none, X buys and B goes back | sure |
| `func_ov008_021aedfc` | `Ov008_GetBoughtPack` | The row of the pack that a bought copy belongs to; the last row has the first copies | sure |
| `func_ov008_021aee54` | `Ov008_GetBoughtCopy` | The number of a bought copy among those of the same pack, or -1 | sure |
| `func_ov008_021aeeac` | `Ov008_StartOpeningScript` | Starts the script of a pack that opens on the upper screen, with no pictures for the cards yet | sure |
| `func_ov008_021aef18` | `Ov008_EndOpeningScript` | Closes that script; the pack is open now, and the cursor goes to its first card | sure |
| `func_ov008_021aefd4` | `Ov008_LoadSmallPackPicture` | Loads the small picture of a pack to one of the OPENING_SLOTS places | sure |
| `func_ov008_021af0a8` | `Ov008_LoadCardPictures` | Loads the small pictures of the five cards of a copy | sure |
| `func_ov008_021af154` | `Ov008_LoadScrolledPacksAndCards` | After the opening page moved by `count` rows: loads the pictures that are new on that side | sure |
| `func_ov008_021af338` | `Ov008_LoadPacksAndCards` | Loads all pictures of the rows on the screen and of one more on each side | sure |
| `func_ov008_021af4c4` | `Ov008_TakeCopyRarity` | The RARITY_ of a bought copy, at least 1. Its two bits are cleared, which also marks the copy as gone for Ov008_FinishOpeningPage | sure |
| `func_ov008_021af588` | `Ov008_ListPackCards` | Lists the cards of a pack that have one of the wanted rarities (CARDS_...), with a 0 at the end, and returns how many there are | sure |
| `func_ov008_021af71c` | `Ov008_DealCards` | Draws the five cards of a bought copy: four different common ones, and one of the rarity of the copy at the end | sure |
| `func_ov008_021afa34` | `Ov008_OpenPack` | Deals the cards of a copy and loads their pictures: for the script, unless no script runs any more, and for the page if its row is near the screen | sure |
| `func_ov008_021afbac` | `Ov008_UpdateInfoForCard` | Shows the card under the cursor on the upper screen, or nothing when it is on a pack | sure |
| `func_ov008_021afc2c` | `Ov008_DrawOpeningCursor` | The cursor around a pack or a card. Up to three rows share 138 pixels | sure |
| `func_ov008_021afca4` | `Ov008_DrawCards` | Draws the five cards of an open copy beside its pack, with a sign for the rarity and one for a card that the player does not have | sure |
| `func_ov008_021afec8` | `Ov008_DrawBoughtPacks` | Draws the packs on the screen and the cards of the open ones | sure |
| `func_ov008_021b01d8` | `Ov008_InitOpeningPage` | Pays for everything that is ordered and sets the page up | sure |
| `func_ov008_021b03b8` | `Ov008_ScrollOpeningPage` | Moves the page to where the pen is on the scroll bar. The cursor stays on a card only when the pack in its row is open | sure |
| `func_ov008_021b04c0` | `Ov008_TouchOpeningPage` | What the pen does while it is down, but for the packs and cards, which Ov008_DrawBoughtPacks and Ov008_DrawCards look after | sure |
| `func_ov008_021b0a14` | `Ov008_DrawOpeningPage` | Draws the page. At the bottom is the button to open all packs, a sign that moves while that goes on, or in the end the button to leave | sure |
| `func_ov008_021b0bc4` | `Ov008_UpdateOpeningPage` | One frame of the page. While no script runs it reads the pen and the keys: up, down, L and R move between the packs, left and right between the cards, A opens a pack, X opens all, Y turns the page of the card's text, and B leaves when all are open | sure |
| `func_ov008_021b16f8` | `Ov008_FinishOpeningPage` | Moves the rarities of the copies that are left together, gives the player the cards and goes back to the packs on the upper screen | sure |
| `func_ov008_021b18a4` | `Ov008_ShowPackInfo` | Shows the pack on the upper screen, or closes its script and hides the two layers with its texts | sure |
| `func_ov008_021b1998` | `Ov008_DrawPackName` | Draws the name of the pack in the middle at the top of the upper screen | sure |
| `func_ov008_021b1ad8` | `Ov008_StartPackText` | Starts the text of the pack again, or its next page. Ov008_DrawPackText draws it line by line | sure |
| `func_ov008_021b1c14` | `Ov008_DrawPercent` | Writes how many of the cards of the pack the player has ("80% collected"), at the bottom right of the upper screen | sure |
| `func_ov008_021b1d08` | `Ov008_DrawNextPageSign` | The moving sign at the bottom right of the upper screen for a text that goes on | sure |
| `func_ov008_021b1e0c` | `Ov008_SetInfoPercent` | Stores the number that Ov008_DrawPercent writes | sure |
| `func_ov008_021b1e20` | `Ov008_SetInfoPack` | Changes the pack on the upper screen: its name, its text and its picture | sure |
| `func_ov008_021b1ee0` | `Ov008_HasMorePackText` | Does the text of the pack have another page? | sure |
| `func_ov008_021b1ef4` | `Ov008_TurnPackTextPage` | Goes to the next page of the text, if there is one and this one is complete | sure |
| `func_ov008_021b1f28` | `Ov008_DrawPackText` | Draws one more line of the text of the pack, until the page is full or the text ends | sure |
| `func_ov008_021b2028` | `Ov008_UpdatePackInfo` | One frame of the upper screen while it shows a pack | sure |
| `func_ov008_021b2064` | `Ov008_InitInfo` | Sets the upper screen up for the first pack and starts the script of its background | sure |
| `func_ov008_021b219c` | `Ov008_FreeInfo` | Closes the scripts and the 3D engine | sure |
| `func_ov008_021b2200` | `Ov008_UpdateCardText` | One frame of the upper screen while it shows a card | sure |
| `func_ov008_021b2244` | `Ov008_DrawCardText` | Calls func_0202d9f8, which draws the text of a card, while the upper screen is on | sure |
| `func_ov008_021b2268` | `Ov008_SetInfoCard` | Changes the card on the upper screen. Nothing happens when it is there already, but for `always` | sure |
| `func_ov008_021b22e4` | `Ov008_ShowCardInfo` | Shows the card on the upper screen with its text, or closes both | sure |
| `func_ov008_021b23ac` | `Ov008_HasMoreCardText` | Does the text of the card have another page? | sure |

`Ov008_Rand` had its name already.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov008_021b23b8` | `gOv008_CursorColours` | Four colours that Ov008_DrawFrame lets pulse in the palette of the cursors | sure |
| `data_ov008_021b23c0` | `gOv008_ButtonFiles` | The four files of pack_bottan | sure |
| `data_ov008_021b23d0` | `gOv008_RarityFiles` | The four files of rare | sure |
| `data_ov008_021b23e0` | `gOv008_NextPageFrames` | The picture of the sign for each of its 20 frames | sure |
| `data_ov008_021b2440` | `gOv008_PackShopSteps` | The three steps | sure |
| `data_ov008_021b270c` | `gOv008_InfoPointer` | Points to gOv008_Info; most code of the upper screen goes through it | sure |
| `data_ov008_021b2710` | `gOv008_CompleteSignJapanese` | The same for Japanese: a star | sure |
| `data_ov008_021b2714` | `gOv008_CompleteSign` | "!", added to "100% collected" | sure |
| `data_ov008_021b2780` | `gOv008_Shop` | The state of the scene, 0x640 bytes; already in proven_objects.txt | sure |
| `data_ov008_021b2dc0` | `gOv008_PackList` | State of the pack list, 8 bytes, cleared in one go | sure |
| `data_ov008_021b2dc8` | `gOv008_CopiesPage` | State of the copies page, 0x1c bytes, cleared in one go | sure |
| `data_ov008_021b2de4` | `gOv008_OpeningPage` | State of the opening page, 0xc8 bytes, cleared in one go | sure |
| `data_ov008_021b2eac` | `gOv008_Info` | State of the upper screen, 0x90 bytes, cleared in one go | sure |

And the paths, each named after its file:

`021b2450` PathRareNclr, `021b2464` PathRareNcer, `021b2478` PathRareNanr, `021b248c` PathRareNcgr,
`021b24a0` PathPackBottanNanr, `021b24bc` PathPackBottanNcgr, `021b24d8` PathPackBottanNcer,
`021b24f4` PathPackBottanNclr, `021b2510` PathBgUe, `021b2528` PathBgFrameOutExt, `021b2548`
PathBgFrameOutAlt, `021b2568` PathBgBackground, `021b2588` PathPack01, `021b259c`
PathObjStockNumeric, `021b25c0` PathObjNumUe, `021b25dc` PathObjStockCursor, `021b25fc`
PathObjSpackCursor, `021b261c` PathObjScardCursor, `021b263c` PathObjNumDp, `021b2658` PathTanka,
`021b266c` PathPackJapanese, `021b2698` PathNoCard, `021b26ac` PathSmallPackJapanese, `021b26c4`
PathSmallPack, `021b26dc` PathCardTexture, `021b26f0` PathObjAnime, `021b2718`
PathPackTextureJapanese, `021b272c` PathPackTexture, `021b2744` PathPageLr.

## Overlay 12

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov012_021c9d60` | `Ov012_FadeOut` | Fades both screens out, unless the next scene starts without a fade | sure |
| `func_ov012_021c9d8c` | `Ov012_OnVBlank` | Given to func_02005800; sends the sprites and loads a new highlight | sure |
| `func_ov012_021c9da0` | `Ov012_MoveCamera` | Moves the camera along its path; it looks at the middle | sure |
| `func_ov012_021c9e1c` | `Ov012_InitCameras` | Sets up two cameras. The first one gets a path that goes round the middle eight times and rises by 1 each time | sure, but the last arguments of the camera functions are not known |
| `func_ov012_021c9f48` | `Ov012_InitRoom` | First step: clears the state and sets video memory, both engines and the 3D engine up | sure |
| `func_ov012_021ca18c` | `Ov012_DrawOutline` | The outline that blinks around the object that was just chosen | sure |
| `func_ov012_021ca2a0` | `Ov012_LoadHitMap` | Loads the hit map: a picture that is never shown, its colours are the numbers of the objects | sure |
| `func_ov012_021ca340` | `Ov012_FreeHitMap` | Frees what Ov012_LoadHitMap loaded | sure |
| `func_ov012_021ca36c` | `Ov012_GetObjectAt` | The object at a point: the colour of the hit map there | sure |
| `func_ov012_021ca3fc` | `Ov012_ShowObjectPicture` | Shows the picture of the chosen object on the upper screen, at once or with a fade | sure |
| `func_ov012_021ca450` | `Ov012_UpdateChosenObject` | Takes the object under the pen, or the one that the cross keys have set, and shows it: its highlight, its text and its picture | sure |
| `func_ov012_021ca6dc` | `Ov012_LoadHighlight` | In the vertical blank: puts the highlight, if there is a new one, into BG0 | sure |
| `func_ov012_021ca814` | `Ov012_LoadBackground` | Loads the background of the lower screen; the one of the room depends on the part of the day | sure |
| `func_ov012_021ca964` | `Ov012_StartRoom` | Second step: layers, background, sprites, the window of overlay 0, the mail button, the cameras and the music | sure |
| `func_ov012_021caea8` | `Ov012_AddSprites` | Adds the sprites of an animation of Room_Obj: one frame of it, or it runs (FRAME_RUNNING) | sure |
| `func_ov012_021caf44` | `Ov012_GetPressedButton` | The button that is pressed, if any | sure |
| `func_ov012_021caf80` | `Ov012_DrawMailButton` | The callback of the mail button. It is one pixel lower while it is pressed | sure |
| `func_ov012_021cb088` | `Ov012_ReadInput` | Lifting the pen from the chosen object, or the A button, opens it; the cross keys go to another one | sure |
| `func_ov012_021cb320` | `Ov012_DrawMenuIcons` | The icons in the computer menu: "Wireless Duel" has one, both lines about Nintendo WFC have the other | sure, but which icon means what comes from the lines they stand at |
| `func_ov012_021cb400` | `Ov012_PlaceMenuIcons` | Finds the places of these icons: left of each choice, which stands in the middle | sure |
| `func_ov012_021cb49c` | `Ov012_UpdateRoom` | Third step: one frame. Returns 1 when the scene is over | sure |
| `func_ov012_021cbeb4` | `Ov012_FreeRoom` | Frees everything that the scene loaded | sure |
| `func_ov012_021cc01c` | `Ov012_RunRoomScene` | Runs one step of the scene; returns 1 after the last one | sure |
| `Ov012_BeginIntroTransition` | `Ov012_FinishRoom` | Fourth step: leaves the object and the choice in its menu for the next scene, and frees everything | sure |

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov012_021cc06c` | `gOv012_ButtonAnimations` | By button: the animation of Room_Obj | sure |
| `data_ov012_021cc078` | `gOv012_ButtonPositions` | By button: where it is | sure |
| `data_ov012_021cc07c` | `gOv012_ButtonCallbacks` | By button: the function that draws it | sure |
| `data_ov012_021cc080` | `gOv012_ButtonSizes` | By button: its size for the pen | sure |
| `data_ov012_021cc0a4` | `gOv012_OutlinePositions` | By object: where Ov012_DrawOutline draws | sure |
| `data_ov012_021cc0b0` | `gOv012_WeekdayFiles` | The sprite files of the days of the week | sure |
| `data_ov012_021cc0d8` | `gOv012_HitMapPaths` | By view | sure |
| `data_ov012_021cc0f0` | `gOv012_HighlightPaths` | By object | sure |
| `data_ov012_021cc108` | `gOv012_NextObjects` | By object and cross key: where the choice goes | sure |
| `data_ov012_021cc120` | `gOv012_ObjectMenus` | By object: heading, choices and number of lines of its menu | sure |
| `data_ov012_021cc138` | `gOv012_BackgroundPaths` | By view and part of the day | sure |
| `data_ov012_021cc150` | `gOv012_CameraPoints` | The path of the camera | sure |
| `data_ov012_021cc180` | `gOv012_RoomFiles` | All sprite files of the scene | sure |
| `data_ov012_021cc1e8` | `gOv012_MapPicturePaths` | By place on the map | sure |
| `data_ov012_021cc3d0` | `gOv012_RoomSteps` | The four steps | sure |
| `data_ov012_021cc6a0` | `gOv012_GameText` | Given to func_0202adf8, which puts the texts there | sure |
| `data_ov012_021cc6dc` | `gOv012_Room` | The state of the scene, 0x510 bytes; already in proven_objects.txt | sure |

And the paths, each named after its file:

`021cc2a0` PathEmpty, `021cc2a4` PathMapGake, `021cc2b8` PathMapMori2, `021cc2cc` PathMapMichi,
`021cc2e0` PathMapMori1, `021cc2f4` PathWeekdayNclr, `021cc308` PathPersonNanr, `021cc31c`
PathPersonNclr, `021cc330` PathMapMinato, `021cc344` PathPersonNcgr, `021cc358` PathWeekdayNcgr,
`021cc36c` PathPersonNcer, `021cc380` PathWeekdayNcer, `021cc394` PathWeekdayNanr, `021cc3a8`
PathMapKaigan1, `021cc3bc` PathMapKaigan2, `021cc3e4` PathMapHitMap, `021cc3fc` PathHighPc,
`021cc414` PathHighBed, `021cc42c` PathHighPda, `021cc444` PathRoomNcer, `021cc45c` PathRoomNanr,
`021cc474` PathRoomNcgr, `021cc48c` PathRoomNclr, `021cc4a4` PathSatelliteNsbca, `021cc4bc`
PathHighDoor, `021cc4d4` PathHighDisk, `021cc4ec` PathSatelliteNsbma, `021cc504` PathSatelliteNsbmd,
`021cc51c` PathRoomHitMap, `021cc534` PathHighChest, `021cc54c` PathMapBackground, `021cc564`
PathMapButtonNcer, `021cc580` PathMapButtonNanr, `021cc59c` PathMapButtonNcgr, `021cc5b8`
PathMapButtonNclr, `021cc5d4` PathRoomBackground, `021cc5f0` PathMapWalkHitMap, `021cc60c`
PathNoGoOut, `021cc628` PathSave, `021cc640` PathSleep, `021cc658` PathNoSleepFormat, `021cc674`
PathNoSleepYet.

Guesses, open points and notes: [`readability-ov008-012-notes.md`](readability-ov008-012-notes.md).
