# Overlay 6 in the EUR version

Overlay 6 uses the keyboard and scroll bar from overlay 5. The scene table in main
(`data_020c4204`) names its eight scenes.

| Scene | Purpose |
|---|---|
| デッキ編成 | Build a deck |
| サイド交換 | Exchange cards with the side deck between duels |
| トレード候補 | Choose cards to trade |
| デッキチューン | Tune a deck |
| レシピビュー | View recipes |
| 制限リスト | Check card limits |
| カードリスト | Browse cards |
| クリア時セーブ | Save after clearing the game |

## Cards and screens

`gOv006_CardStore` holds the saved recipes and five lists of cards. The trunk, deck, side deck,
fusion deck and related cards each have a filtered and sorted view.

The lower screen shows a card list, recipes or packs. A menu, a dialog or a card dragged with the
stylus can appear over the page. The upper screen shows the selected pack or card. A card can
appear with its text or with its 3D model.

## Headers

- `ov006_core.h` declares the objects and functions of overlay 6.
- `ov006_tables.h` describes the tables of positions, buttons, pictures, colours and menu items.
- `ov006_scene.h` holds the inline functions shared by all eight scenes.
- In `scene2d.h` the scenes use `unk01c`, `searchPlace` (0x28), `timedDuel` (0xbb0) and `player`
  (0xc3c) in the shared state and `repeatedFast` (0x58) in `Keys`.
- `card_monster.h` describes the model table in main. Overlays 6 and 7 share the first view.
  `Ov006_UpdateModel` reads the second set of coordinates when the player changes the view.

## Files

Each scene has one file with its step table at the end. In the ROM, the scenes occupy eight
consecutive ranges of code. Each has its own copy of the same helpers. The step tables follow
the same order in the data.

Most other functions and tables have a file each. The small card menus share
`gOv006_CardMenuItems.c` because their order in the ROM matches the compiler's ordering.
The font memory and `gOv006_CardStore` each occupy a single object. The variables between
large objects are in `src/overlay006/bss/*.s`.

## Functions

### Scenes

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021b2280` | `Ov006_RunDeckEditScene` | Calls the step of the scene from its table; the table of scenes in main: デッキ編成 | sure |
| `func_ov006_021b22c8` | `Ov006_RunWifiDeckEditScene` | The same steps; overlay 4 starts it from the Wi-Fi scene and it goes back there | sure |
| `func_ov006_021b2324` | `Ov006_InitDeckEdit` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b23c8` | `Ov006_FinishDeckEdit` | Step 1: gives everything back | sure |
| `func_ov006_021b2400` | `Ov006_InitDeckEditScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b2620` | `Ov006_CloseDeckEditScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b2668` | `Ov006_UpdateDeckEditScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b2690` | `Ov006_DrawDeckEditScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b26e0` | `Ov006_OpenDeckEditPage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b2760` | `Ov006_CloseDeckEditPage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b2804` | `Ov006_UpdateDeckEditPage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b287c` | `Ov006_OpenDeckEditRecipes` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b28c0` | `Ov006_CloseDeckEditRecipes` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b2970` | `Ov006_UpdateDeckEditRecipes` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b29b0` | `Ov006_OpenDeckNameEntry` | Gives the name of the deck to the keyboard of overlay 5 | sure |
| `func_ov006_021b2a58` | `Ov006_CloseDeckNameEntry` | Takes the typed name for the deck when it was accepted | sure |
| `func_ov006_021b2b08` | `Ov006_UpdateDeckNameEntry` | One frame of the keyboard | sure |
| `func_ov006_021b2b28` | `Ov006_OpenRecipeNameEntry` | Gives the name of a recipe to the keyboard | sure |
| `func_ov006_021b2bd4` | `Ov006_CloseRecipeNameEntry` | Takes the typed name and saves the recipe | sure |
| `func_ov006_021b2c9c` | `Ov006_UpdateRecipeNameEntry` | One frame of the keyboard | sure |
| `func_ov006_021b2cbc` | `Ov006_OpenDeckEditRecipePage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b2d5c` | `Ov006_CloseDeckEditRecipePage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b2de0` | `Ov006_UpdateDeckEditRecipePage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b2e58` | `Ov006_RunSideExchangeScene` | Calls the step of the scene from its table; the table of scenes: サイド交換 | sure |
| `func_ov006_021b2eac` | `Ov006_InitSideExchange` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b2f70` | `Ov006_FinishSideExchange` | Step 1: gives everything back | sure |
| `func_ov006_021b2fb0` | `Ov006_InitSideExchangeScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b31d0` | `Ov006_CloseSideExchangeScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b3218` | `Ov006_UpdateSideExchangeScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b3240` | `Ov006_DrawSideExchangeScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b3290` | `Ov006_OpenSideExchangePage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b3318` | `Ov006_CloseSideExchangePage` | Step 3 closes the cards and screens, then sets the finish step | sure |
| `func_ov006_021b33c4` | `Ov006_UpdateSideExchangePage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b343c` | `Ov006_RunTradeListScene` | Calls the step of the scene from its table; the table of scenes: トレード候補 | sure |
| `func_ov006_021b3498` | `Ov006_InitTradeList` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b355c` | `Ov006_FinishTradeList` | Step 1: gives everything back | sure |
| `func_ov006_021b359c` | `Ov006_InitTradeListScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b37bc` | `Ov006_CloseTradeListScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b3804` | `Ov006_UpdateTradeListScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b382c` | `Ov006_DrawTradeListScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b387c` | `Ov006_OpenTradeListPage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b38fc` | `Ov006_CloseTradeListPage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b39a4` | `Ov006_UpdateTradeListPage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b3a1c` | `Ov006_RunDeckTuneScene` | Calls the step of the scene from its table; the table of scenes: デッキチューン | sure |
| `func_ov006_021b3a64` | `Ov006_InitDeckTune` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b3b08` | `Ov006_FinishDeckTune` | Step 1: gives everything back | sure |
| `func_ov006_021b3b40` | `Ov006_InitDeckTuneScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b3d60` | `Ov006_CloseDeckTuneScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b3da8` | `Ov006_UpdateDeckTuneScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b3dd0` | `Ov006_DrawDeckTuneScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b3e20` | `Ov006_OpenDeckTunePage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b3ea0` | `Ov006_CloseDeckTunePage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b3f10` | `Ov006_UpdateDeckTunePage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b3f88` | `Ov006_RunRecipeViewScene` | Calls the step of the scene from its table; the table of scenes: レシピビュー | sure |
| `func_ov006_021b3fd8` | `Ov006_RunSendRecipeScene` | The same steps with use 1; the page asks "send this recipe?" (dialog 11) and the number goes to the wireless scene | sure |
| `func_ov006_021b4048` | `Ov006_RunReceiveRecipeScene` | The same steps with use 2; the page has the title "Receive Recipe" | sure |
| `func_ov006_021b40ac` | `Ov006_InitRecipeView` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b43a0` | `Ov006_FinishRecipeView` | Step 1: gives everything back | sure |
| `func_ov006_021b43d8` | `Ov006_InitRecipeViewScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b45f8` | `Ov006_CloseRecipeViewScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b4640` | `Ov006_UpdateRecipeViewScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b4668` | `Ov006_DrawRecipeViewScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b46b8` | `Ov006_OpenRecipeViewRecipes` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b46fc` | `Ov006_CloseRecipeViewRecipes` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b47d8` | `Ov006_UpdateRecipeViewRecipes` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b4818` | `Ov006_OpenRecipeViewPage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b48b8` | `Ov006_CloseRecipeViewPage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b493c` | `Ov006_UpdateRecipeViewPage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b49b4` | `Ov006_RunLimitListScene` | Calls the step of the scene from its table; the table of scenes: 制限リスト | sure |
| `func_ov006_021b49fc` | `Ov006_InitLimitList` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b4aa0` | `Ov006_FinishLimitList` | Step 1: gives everything back | sure |
| `Ov006_FullInit` | `Ov006_InitLimitListScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b4cf8` | `Ov006_CloseLimitListScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b4d40` | `Ov006_UpdateLimitListScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b4d68` | `Ov006_DrawLimitListScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b4db8` | `Ov006_OpenLimitListPage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b4e38` | `Ov006_CloseLimitListPage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b4ea8` | `Ov006_UpdateLimitListPage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b4f20` | `Ov006_RunCardListScene` | Calls the step of the scene from its table; the table of scenes: カードリスト | sure |
| `func_ov006_021b4f68` | `Ov006_InitCardList` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b5074` | `Ov006_FinishCardList` | Step 1: gives everything back | sure |
| `func_ov006_021b50b0` | `Ov006_InitCardListScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b52d0` | `Ov006_CloseCardListScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b5318` | `Ov006_UpdateCardListScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b5340` | `Ov006_DrawCardListScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b5390` | `Ov006_OpenCardListPacks` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b53d4` | `Ov006_CloseCardListPacks` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b543c` | `Ov006_UpdateCardListPacks` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b5490` | `Ov006_OpenCardListPage` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b5524` | `Ov006_CloseCardListPage` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b559c` | `Ov006_UpdateCardListPage` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b5614` | `Ov006_RunClearSaveScene` | Calls the step of the scene from its table; the table of scenes: クリア時セーブ | sure |
| `func_ov006_021b565c` | `Ov006_InitClearSave` | Step 0: loads the texts, the fonts and the cards, starts the music | sure |
| `func_ov006_021b56d8` | `Ov006_FinishClearSave` | Step 1: gives everything back | sure |
| `func_ov006_021b5704` | `Ov006_InitClearSaveScreens` | Clears the video memory, gives the banks out and sets both engines up | sure |
| `func_ov006_021b5924` | `Ov006_CloseClearSaveScreens` | Turns both screens off and closes the scripts | sure |
| `func_ov006_021b596c` | `Ov006_UpdateClearSaveScripts` | Updates the script player and the 3D objects | sure |
| `func_ov006_021b5994` | `Ov006_DrawClearSaveScripts` | Draws the script player and the 3D objects | sure |
| `func_ov006_021b59e4` | `Ov006_OpenClearSaveDialog` | A step: sets the screens up and starts the page | sure |
| `func_ov006_021b5a2c` | `Ov006_CloseClearSaveDialog` | A step: ends the page; its result chooses the next step | sure |
| `func_ov006_021b5a54` | `Ov006_UpdateClearSaveDialog` | A step: one frame of the page and of the upper screen | sure |
| `func_ov006_021b5b70` | `Ov006_RunClearSaveRequest` | Opens a dialog, or saves the game with func_02008888, as the request of the last frame says | sure |

### The cards

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021b5c24` | `Ov006_ConstructCardStore` | Empty; `__sinit_ov006_021cb898` calls it for `gOv006_CardStore` | sure |
| `func_ov006_021b5c28` | `Ov006_DestroyCardStore` | Empty; registered as the destructor of `gOv006_CardStore` | sure |
| `func_ov006_021b5c2c` | `Ov006_InitStoreForDeckEdit` | Clears the store and fills it from the deck of the saved game; only the deck building scene calls it | sure |
| `func_ov006_021b5db4` | `Ov006_FinishStoreForDeckEdit` | Packs the lists and copies them to the deck of the saved game | sure |
| `func_ov006_021b5dec` | `Ov006_InitStoreForRecipes` | Loads only the recipes and the limits; the recipe view and the card list call it | sure |
| `func_ov006_021b5f50` | `Ov006_FinishStoreForRecipes` | Frees the genres; called where the scenes above end | sure |
| `func_ov006_021b5f60` | `Ov006_KeepDeck` | Packs the deck and copies the sort orders and filters aside, before a recipe is shown | sure |
| `func_ov006_021b5fe4` | `Ov006_RestoreDeck` | Reads back all that `Ov006_KeepDeck` wrote | sure |
| `func_ov006_021b60a4` | `Ov006_ShowRecipe` | Copies one of four kinds of decks and rebuilds the lists with `anyCard` set | sure |
| `func_ov006_021b6250` | `Ov006_ShowPackCards` | Fills the trunk with the cards of a pack and rebuilds that list | sure |
| `func_ov006_021b6364` | `Ov006_InitStoreForSideExchange` | Takes the deck of the player in this duel (`func_020124a4`); only the side exchange calls it | sure |
| `func_ov006_021b64d0` | `Ov006_FinishStoreForSideExchange` | Puts that deck back (`func_02012454`) when `save` is set | sure |
| `func_ov006_021b6508` | `Ov006_InitStoreForTradeList` | Takes the deck out of the trunk, then the cards of deck 0; only the trade list calls it | sure |
| `func_ov006_021b6694` | `Ov006_FinishStoreForTradeList` | Puts the list back as deck 0 when `save` is set | sure |
| `func_ov006_021b66c4` | `Ov006_InitStoreForDeckTune` | Reads two decks from ydc files, one as the deck and one as the trunk; only the deck tune calls it | sure |
| `func_ov006_021b6870` | `Ov006_FinishStoreForDeckTune` | Puts the new deck back as deck 0 | sure |
| `func_ov006_021b6898` | `Ov006_InitStoreForLimitList` | Moves each card with a limit under 3 to the list of its limit; only the limit list calls it | sure |
| `func_ov006_021b6ac8` | `Ov006_FinishStoreForLimitList` | Frees the genres; the limit list calls it when it ends | sure |
| `func_ov006_021b6ad8` | `Ov006_HasRecipe` | Tests a bit in `hasOwn` or `hasSample`, or asks main | sure |
| `func_ov006_021b6bac` | `Ov006_GetRecipeCount` | Returns `ownCount` or `sampleCount` | sure |
| `func_ov006_021b6be0` | `Ov006_GetRecipe` | Returns the address of one deck of the four kinds | sure |
| `func_ov006_021b6c30` | `Ov006_GetRecipePercent` | Returns what `func_02012418` counted; the recipe page prints it with % | sure |
| `func_ov006_021b6ca0` | `Ov006_GetRecipeNumber` | Returns the number that main has for a recipe | sure |
| `func_ov006_021b6d00` | `Ov006_GetShownCount` | Returns `shownCounts` or `copyCounts` | sure |
| `func_ov006_021b6d1c` | `Ov006_GetShownCard` | Returns the card number of an entry that the page shows | sure |
| `func_ov006_021b6dac` | `Ov006_GetShownAmount` | Returns the amount of the same entry | sure |
| `func_ov006_021b6e3c` | `Ov006_FindShownCard` | Looks for a card in the list on the page and returns its index | sure |
| `func_ov006_021b6f18` | `Ov006_GetSectionStart` | Returns an entry of `sections` or `copySections` | sure |
| `func_ov006_021b6f50` | `Ov006_GetCardAmount` | Finds a card in a list by its number and returns how many copies there are | sure |
| `func_ov006_021b7010` | `Ov006_CountSameCards` | Adds up the copies of all cards for which `func_0202df78` is true | sure |
| `func_ov006_021b70fc` | `Ov006_FindCardOverLimit` | Compares the copies in deck, side deck and fusion deck with `func_0202b9b0` | sure |
| `func_ov006_021b7240` | `Ov006_MoveCards` | Takes copies out of one sorted list and puts them into another one | sure |
| `func_ov006_021b75f0` | `Ov006_MoveAndShowCards` | Calls `Ov006_MoveCards`, then does the same with the filtered and sorted lists | sure |
| `func_ov006_021b79ac` | `Ov006_DeleteRecipe` | Clears a recipe, its bit and its percent, and calls `func_02009278` | sure |
| `func_ov006_021b7a20` | `Ov006_SaveRecipe` | Copies the packed deck to a recipe and calls `func_020091f4` | sure |
| `func_ov006_021b7aa0` | `Ov006_LoadRecipeIntoDeck` | Copies a recipe to `deck` and rebuilds the lists from the cards of the player | sure |
| `func_ov006_021b7b48` | `Ov006_EmptyDeck` | Fills the trunk again and rebuilds all lists without a deck; dialog 14 asks before it | sure |
| `func_ov006_021b7b78` | `Ov006_RebuildLists` | Trunk, deck and then each list again | sure |
| `func_ov006_021b7bb0` | `Ov006_RebuildList` | Filters, copies, sorts and indexes one list | sure |
| `func_ov006_021b7c94` | `Ov006_SetSortOrder` | Writes `gOv006_SortOrders` | sure |
| `func_ov006_021b7cac` | `Ov006_GetSortOrder` | Reads `gOv006_SortOrders` | sure |
| `func_ov006_021b7cc0` | `Ov006_SetFilter` | Writes `gOv006_Filters` | sure |
| `func_ov006_021b7ce0` | `Ov006_GetFilter` | Reads `gOv006_Filters` | sure |
| `func_ov006_021b7cfc` | `Ov006_FillTrunk` | Goes through all cards of the game and takes those that the player has or has seen | sure |
| `func_ov006_021b7db0` | `Ov006_FillTrunkFromPack` | The same for the cards of one pack (`func_0202b6cc`) | sure |
| `func_ov006_021b7e80` | `Ov006_TakeDeckFromTrunk` | Moves the cards of `deck` from the trunk to lists 1 to 3 | sure |
| `func_ov006_021b7f6c` | `Ov006_AddDeckToTrunk` | Moves the cards of `deck` from nowhere to the trunk | sure |
| `func_ov006_021b805c` | `Ov006_PackDeck` | Writes lists 1 to 3 into a `Deck`, one number for each copy | sure |
| `func_ov006_021b81dc` | `Ov006_FilterList` | Copies the entries that `Ov006_PassesFilters` lets through | sure |
| `func_ov006_021b831c` | `Ov006_CopyList` | Copies a list, filtered or not, to where it is sorted | sure |
| `func_ov006_021b843c` | `Ov006_ClearList` | Clears a list and its counts | sure |
| `func_ov006_021b8544` | `Ov006_IndexSections` | Writes the first index of each section, the copies and the counts of the kinds | sure |
| `func_ov006_021b8a88` | `Ov006_LoadRecipes` | Reads all recipes with `func_02008f24` and counts them | sure |
| `func_ov006_021b8bf4` | `Ov006_LoadCardLimits` | Writes `func_0202b9b0` of each card to a table | sure |
| `func_ov006_021b8c50` | `Ov006_LoadReadings` | Loads bin/CARD_Indx_R.bin and bin/CARD_Name_R.bin | sure |
| `func_ov006_021b8cb8` | `Ov006_FreeReadings` | Frees both | sure |
| `func_ov006_021b8d08` | `Ov006_GetReading` | Returns the reading of one card from these two files | sure |
| `func_ov006_021b8d30` | `Ov006_LoadGenres` | Loads bin/CARD_Genre.bin into `gOv006_Order.genres` | sure |
| `func_ov006_021b8d6c` | `Ov006_FreeGenres` | Frees it | sure |
| `func_ov006_021b8d9c` | `Ov006_HasGenre` | Tests the bit of a genre for a card | sure |
| `func_ov006_021b8de0` | `Ov006_AllocRelatedCards` | Allocates room for one card number for each card of the game | sure |
| `func_ov006_021b8e1c` | `Ov006_FreeRelatedCards` | Frees it | sure |
| `func_ov006_021b8e4c` | `Ov006_FindRelatedCards` | Asks main for the related cards, sorts them and takes doubles out | sure |
| `func_ov006_021b8f7c` | `Ov006_GetRelatedCount` | Returns `relatedCount` | sure |
| `func_ov006_021b8f88` | `Ov006_GetRelatedCard` | Returns one of the related cards, or 0 | sure |
| `func_ov006_021b8fa8` | `Ov006_ChooseSortKeys` | Makes the bits of `gOv006_Order.sortKeys` from the sort order of a list | sure |
| `func_ov006_021b9000` | `Ov006_CompareEntries` | Compares two entries by card number; for searches and sorting | sure |
| `func_ov006_021b9010` | `Ov006_CompareCards` | Compares two cards by each key that is set | sure |
| `func_ov006_021b940c` | `Ov006_CompareCardsKnownFirst` | The same, with a last place for cards that `func_0202bb20` says the player has not seen | sure |
| `func_ov006_021b9a00` | `Ov006_PassesFilters` | Compares a card with each filter of a list that has a value | sure |
| `func_ov006_021b9c88` | `Ov006_CompareCardIds` | Compares two card numbers | sure |
| `func_ov006_021b9c98` | `Ov006_GetLetterSection` | Finds a letter in a table of kana, or in one for ASCII, and returns its section | sure |
| `func_ov006_021b9d1c` | `Ov006_CompareLetters` | Compares two letters in Shift-JIS after a swap of their bytes | sure |
| `func_ov006_021b9d58` | `Ov006_GetPointsSection` | Finds the range of points in a table of 28 ranges | sure |
| `func_ov006_021b9d98` | `Ov006_ComparePointsToRange` | Compares points with the first and last value of a range | sure |
| `func_ov006_021b9dec` | `Ov006_PrintNumber` | Prints with the format "%d" | sure |
| `func_ov006_021b9e08` | `Ov006_PrintWideNumber` | Writes each digit as a letter of two bytes | sure |

### The list page

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021b9ef0` | `Ov006_ConstructListPage` | Empty; `__sinit_ov006_021cb8c4` calls it for `gOv006_ListPage` | sure |
| `func_ov006_021b9ef4` | `Ov006_DestroyListPage` | Empty; registered as the destructor of the same object | sure |
| `func_ov006_021b9ef8` | `Ov006_InitListPage` | Clears 0x674 bytes, stores its arguments as mode and time limit and reads the saved bits for the pictures | sure |
| `func_ov006_021ba090` | `Ov006_FinishListPage` | Collects bit 0x20 of the five views and writes them to one of three bytes of the saved game | sure |
| `func_ov006_021ba0f0` | `Ov006_UpdateListPage` | Counts frames and steps: opens the page, waits, takes input, ends | sure |
| `func_ov006_021ba1f0` | `Ov006_DrawListPage` | Only returns 1; the scenes call it with the other draw functions | sure |
| `func_ov006_021ba1f8` | `Ov006_OpenListPage` | Starts the script, gives it 41 paths and draws every part once | sure |
| `func_ov006_021ba364` | `Ov006_UpdateListInput` | Reads the pen and the keys and gives them to the popup, the dialog, the drag or the page; its 1 ends the page | sure |
| `func_ov006_021bb954` | `Ov006_PressListButton` | One case for each button number, with the sound and the action | sure |
| `func_ov006_021bbdc0` | `Ov006_UpdateListBackground` | Sets shared values 2 and 3 of the script by page and list | sure |
| `func_ov006_021bbe7c` | `Ov006_UpdateListCursors` | Places sprites 0 and 1 at the button and at the card | sure |
| `func_ov006_021bc0cc` | `Ov006_UpdateListCards` | Writes `/card24/%04d` for each card on the screen and places its sprite | sure |
| `func_ov006_021bc45c` | `Ov006_UpdateListButtons` | Places the 32 sprites of `BUTTON_...`; the pressed one gets the third number of its table row | sure |
| `func_ov006_021bcb94` | `Ov006_UpdateTimeAndDifference` | Divides the seconds left by 60 for two parts and shows the change of the deck's size with a sign | sure |
| `func_ov006_021bcedc` | `Ov006_UpdateListIcons` | Takes the icon for the value of the sort order and of each filter; then one small card for each copy | sure |
| `func_ov006_021bd6bc` | `Ov006_GetSelectedIndex` | Row and column plus the first row; -1 behind the end | sure |
| `func_ov006_021bd700` | `Ov006_SelectIndex` | Divides an index into first row, row and column | sure |
| `func_ov006_021bd7cc` | `Ov006_BringRowIntoView` | Moves `first` until `row` is between 0 and the number of rows | sure |
| `func_ov006_021bd864` | `Ov006_LimitMenuPosition` | Limits `buttonPlace` to 1..3 or 0..2 while the related cards are shown | sure |
| `func_ov006_021bd8ac` | `Ov006_OpenListMenu` | Chooses the menu by button, sort order, list and frame and calls `Ov006_OpenPopup` | sure |
| `func_ov006_021bdcdc` | `Ov006_ToggleListView` | Inverts `pictures` and selects the same card again | sure |
| `func_ov006_021bddd4` | `Ov006_RunListRequest` | Copies the request, clears it and has one case for each kind | sure |
| `func_ov006_021be0b0` | `Ov006_MoveSelectedCard` | Checks the limits of the lists (80, 15, 30, 10 for a trade, 3 copies) and calls `Ov006_MoveAndShowCards` | sure |
| `func_ov006_021be4d0` | `Ov006_AskToFinishDeck` | Asks for the dialog "Finish Deck Construction. Ok?" or for one that says what is wrong | sure |
| `func_ov006_021be558` | `Ov006_AskToFinishSideExchange` | Compares `amounts` and `firstAmounts` of the deck; asks for dialog 18 or 19 | sure |
| `func_ov006_021be598` | `Ov006_AskToFinishTradeList` | Asks for dialog 21, "You have finished selecting cards you want to trade. OK?" | sure |
| `func_ov006_021be5b8` | `Ov006_UpdateListView` | Writes `count`, `rows`, `scrolls` and `hasRelated` of a view | sure |
| `func_ov006_021be6f4` | `Ov006_SetUpListScrollBar` | Fills the scroll bar of overlay 5 from the view and one of two tables of areas | sure |
| `func_ov006_021be878` | `Ov006_UpdateHasFilter` | Sets `hasFilter` when one of the seven filters has a value | sure |
| `func_ov006_021be8c4` | `Ov006_GetSecondsLeft` | `Ov006_GetFramesLeft` divided by 60 and rounded up | sure |
| `func_ov006_021be8ec` | `Ov006_GetFramesLeft` | 10800 frames less those since `startFrame` | sure |
| `func_ov006_021be948` | `Ov006_FindTouchedInList` | Compares a point with the tables of areas and says what is there | sure |
| `func_ov006_021bee68` | `Ov006_ShowListText` | Turns BG3 of the sub engine on or off | sure |
| `func_ov006_021beec4` | `Ov006_InitListText` | Sets up BG3 of the sub engine and its text area | sure |
| `func_ov006_021bef6c` | `Ov006_DrawListDeckName` | Draws the name of recipe 0 of kind 2, the player's deck | sure |
| `func_ov006_021bf01c` | `Ov006_DrawSideDifference` | Texts 0x476 to 0x47a: "Move %s cards to your Deck." and others | sure |
| `func_ov006_021bf2a4` | `Ov006_DrawTradeCount` | Texts 0x47f to 0x482: "You can select %s more cards." and others | sure |
| `func_ov006_021bf454` | `Ov006_DrawLimitName` | Text 0x489 + list: "All Forbidden/Limited Cards", "Forbidden Cards" and so on | sure |
| `func_ov006_021bf4fc` | `Ov006_DrawListPackName` | The name of the pack on the page or text 0x1cd, "All Cards" | sure |
| `func_ov006_021bf5e4` | `Ov006_DrawCardPack` | Text 0x49b, "Found in which pack:", and the name of that pack | sure |
| `func_ov006_021bf844` | `Ov006_DrawListRows` | Name, limit, amounts, level, attack and defence of each card on the screen | sure |
| `func_ov006_021c0c14` | `Ov006_DrawKindCounts` | The nine numbers of `kindCounts` for the list | sure |
| `func_ov006_021c0dc8` | `Ov006_DrawListCounts` | The number of copies in each list, with the number that passes the filters | sure |
| `func_ov006_021c11c8` | `Ov006_LoadListIcons` | Loads /trunk/info_icon, info_num and info_limit | sure |
| `func_ov006_021c12fc` | `Ov006_LoadAttributeIcon` | Loads /duel2d/attr16_%s | sure |
| `func_ov006_021c13c4` | `Ov006_LoadTypeIcon` | Loads /duel2d/type16_%s | sure |
| `func_ov006_021c148c` | `Ov006_LoadSpellTrapIcon` | Loads /duel2d/icon16_%s | sure |

### The 3D model

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c1554` | `Ov006_ConstructModelView` | Empty; the static initialiser calls it for `gOv006_ModelView` | sure |
| `func_ov006_021c1558` | `Ov006_DestroyModelView` | Empty; registered as the destructor | sure |
| `func_ov006_021c155c` | `Ov006_InitModelView` | Clears 0x20 bytes, with -1 for the shown model | sure |
| `func_ov006_021c159c` | `Ov006_FinishModelView` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021c15a4` | `Ov006_UpdateModelView` | Opens the script in frame 2, shows the background later and waits until the script closes | sure |
| `func_ov006_021c1650` | `Ov006_DrawModelView` | Only returns 1; the scenes call it with the other draw functions | sure |
| `func_ov006_021c1658` | `Ov006_SetModelCard` | Stores the card; the list page gives it the chosen card | sure |
| `func_ov006_021c1664` | `Ov006_SetModelSecondView` | Stores the second view and says that it changed; L and R in the card list and a button turn it | sure |
| `func_ov006_021c1678` | `Ov006_IsModelSecondView` | Returns that member | sure |
| `func_ov006_021c1680` | `Ov006_OpenModelView` | Starts the script 0x020fd470 and loads the background | sure |
| `func_ov006_021c16c8` | `Ov006_UpdateModelScript` | Only calls `Ov006_UpdateModel` | sure |
| `func_ov006_021c16d8` | `Ov006_LoadModelBackground` | Loads /trunk/detail_base02 to BG1 of the main engine | sure |
| `func_ov006_021c1770` | `Ov006_ShowModelBackground` | Turns BG1 of the main engine on or off | sure |
| `func_ov006_021c17c8` | `Ov006_UpdateModel` | Gives object 0 of the script the line of the card in `data_020c9694` | sure |
| `func_ov006_021c1958` | `Ov006_FindCardModel` | Searches `data_020c9694` for the card that `func_0202bcb0` returns | sure |

### The recipe page

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c19a0` | `Ov006_ConstructRecipePage` | Empty; the static initialiser calls it for `gOv006_RecipePage` | sure |
| `func_ov006_021c19a4` | `Ov006_DestroyRecipePage` | Empty; registered as the destructor | sure |
| `func_ov006_021c19a8` | `Ov006_InitRecipePage` | Clears 0x105c bytes and stores whether the page starts on the list | sure |
| `func_ov006_021c19e4` | `Ov006_FinishRecipePage` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021c19ec` | `Ov006_UpdateRecipePage` | Seven steps: start, menu, to the list, list, back to the menu, closing, done | sure |
| `func_ov006_021c1cb8` | `Ov006_DrawRecipePage` | Only returns 1; the scenes call it with the other draw functions | sure |
| `func_ov006_021c1cc0` | `Ov006_OpenRecipeMenu` | Closes the scripts of the list, opens that of the menu and draws its texts | sure |
| `func_ov006_021c1d74` | `Ov006_UpdateRecipeMenu` | Pen and keys on seven buttons in two rows and one to go back | sure |
| `func_ov006_021c215c` | `Ov006_PressRecipeMenuButton` | A switch over the button at the cursor; the texts 0x44a to 0x451 say what each one does | sure |
| `func_ov006_021c2280` | `Ov006_OpenRecipeList` | Closes the script of the menu, opens those of the list and draws its texts | sure |
| `func_ov006_021c2510` | `Ov006_UpdateRecipeList` | Pen and keys on six rows, two tabs, a scroll bar and two buttons | sure |
| `func_ov006_021c2f34` | `Ov006_ChooseRecipe` | Called for A and for a touch on the chosen row; for each purpose a dialog or a result | sure |
| `func_ov006_021c31d0` | `Ov006_UpdateRecipeBackground` | Shows the pictures of the scripts and chooses one for the open tab | sure |
| `func_ov006_021c32ac` | `Ov006_UpdateRecipeMenuCursor` | Puts one sprite on the button at the cursor | sure |
| `func_ov006_021c3384` | `Ov006_UpdateRecipeMenuButtons` | Eight sprites from the table of the menu | sure |
| `func_ov006_021c34c0` | `Ov006_UpdateSignalStrength` | One sprite with the value of `func_02034810`, hidden without a link | sure |
| `func_ov006_021c358c` | `Ov006_UpdateRecipeCursor` | Two sprites on the chosen row | sure |
| `func_ov006_021c3714` | `Ov006_UpdateRecipeButtons` | Eight sprites from the table of the list, the thumb of the scroll bar included | sure |
| `func_ov006_021c39f8` | `Ov006_UpdateRecipePercents` | Three digits and a sign for each row, from `Ov006_GetRecipePercent` | sure |
| `func_ov006_021c3c78` | `Ov006_UpdateRecipeCards` | 125 sprites (80, 15 and 30) with the cards of the chosen recipe | sure |
| `func_ov006_021c4028` | `Ov006_BringRecipeIntoView` | Moves the first row until the cursor is in one of the six rows | sure |
| `func_ov006_021c40b0` | `Ov006_RunRecipeRequest` | Saves, reads or deletes the chosen recipe, empties or resets the deck, or opens a dialog | sure |
| `func_ov006_021c426c` | `Ov006_SetUpRecipeScrollBar` | Copies five areas and the place in the list to `gOv005_ScrollBar` | sure |
| `func_ov006_021c4348` | `Ov006_FindTouchedInRecipeMenu` | Compares a point with eight areas | sure |
| `func_ov006_021c43bc` | `Ov006_FindTouchedInRecipeList` | Compares a point with two buttons, two tabs and six rows | sure |
| `func_ov006_021c4518` | `Ov006_ShowRecipeText` | Turns BG3 of the sub engine on or off | sure |
| `func_ov006_021c4574` | `Ov006_InitRecipeMenuText` | Three text areas and their palettes for the menu | sure |
| `func_ov006_021c46c0` | `Ov006_DrawRecipeMenuTitle` | Text 0x449, "Deck Menu" | sure |
| `func_ov006_021c4768` | `Ov006_DrawRecipeMenuDeckName` | The name of the player's deck beside the title | sure |
| `func_ov006_021c480c` | `Ov006_DrawRecipeMenuHelp` | One line for the button at the cursor, from `gOv006_RecipeMenuTexts` | sure |
| `func_ov006_021c48e0` | `Ov006_InitRecipeListText` | Four or five text areas and their palettes for the list | sure |
| `func_ov006_021c4b20` | `Ov006_DrawRecipeListTitle` | The title for the purpose, from `gOv006_RecipePageKinds` | sure |
| `func_ov006_021c4bd4` | `Ov006_DrawRecipeNames` | The names of the recipes in the six rows | sure |
| `func_ov006_021c4cc4` | `Ov006_DrawRecipeSource` | Text 0x49c, "Received from:", and the name of a duelist | sure |
| `func_ov006_021c4ec4` | `Ov006_DrawRecipeTabNames` | Texts 0x45b and 0x45c, "My Recipe" and "Sample Recipe" | sure |

### The pack page

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c507c` | `Ov006_ConstructPackPage` | Empty; the static initialiser calls it for `gOv006_PackPage` | sure |
| `func_ov006_021c5080` | `Ov006_DestroyPackPage` | Empty; registered as the destructor | sure |
| `func_ov006_021c5084` | `Ov006_InitPackPage` | Clears 0x230 bytes, stores whether the place in the list is kept, and counts the cards | sure |
| `func_ov006_021c50c4` | `Ov006_FinishPackPage` | Only returns 1; the scene calls it at its end | sure |
| `func_ov006_021c50cc` | `Ov006_UpdatePackPage` | Four steps: start, list, closing, done | sure |
| `func_ov006_021c52b0` | `Ov006_DrawPackPage` | Only returns 1; the scene calls it with the other draw functions | sure |
| `func_ov006_021c52b8` | `Ov006_OpenPackPage` | Opens two scripts and draws the texts | sure |
| `func_ov006_021c53bc` | `Ov006_UpdatePackInput` | Pen and keys on six rows, a scroll bar and three buttons; gives the row to `gOv006_PackInfo` | sure |
| `func_ov006_021c5a5c` | `Ov006_ChoosePack` | Called for a touch on the chosen row; stores the pack as the result | sure |
| `func_ov006_021c5b00` | `Ov006_CountPackCards` | Counts the cards that the player has, of all cards and of each pack | sure |
| `func_ov006_021c5cc0` | `Ov006_UpdatePackBackground` | Shows the picture of the script | sure |
| `func_ov006_021c5d00` | `Ov006_LoadPackBackground` | Loads /trunk/detail_base02 to BG1 of the main engine | sure |
| `func_ov006_021c5d98` | `Ov006_ShowPackBackground` | Turns BG1 of the main engine on or off | sure |
| `func_ov006_021c5df0` | `Ov006_UpdatePackCursor` | Two sprites on the chosen row | sure |
| `func_ov006_021c5f44` | `Ov006_UpdatePackButtons` | Seven sprites from a table, the thumb of the scroll bar included | sure |
| `func_ov006_021c6104` | `Ov006_UpdatePackPercents` | Three digits and a sign for each row | sure |
| `func_ov006_021c63cc` | `Ov006_BringPackIntoView` | Moves the first row until the cursor is in one of the six rows | sure |
| `func_ov006_021c6454` | `Ov006_SetUpPackScrollBar` | Copies five areas and the place in the list to `gOv005_ScrollBar` | sure |
| `func_ov006_021c6530` | `Ov006_FindTouchedInPackPage` | Compares a point with three buttons and six rows | sure |
| `func_ov006_021c6640` | `Ov006_ShowPackText` | Turns BG3 of the sub engine on or off | sure |
| `func_ov006_021c669c` | `Ov006_InitPackText` | Two text areas and their palettes | sure |
| `func_ov006_021c6798` | `Ov006_DrawPackPageTitle` | Text 0x459, "Card List" | sure |
| `func_ov006_021c6840` | `Ov006_DrawPackNames` | The names of the packs in the six rows; the first one is "All Cards" | sure |

### The card on the upper screen

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c695c` | `Ov006_ConstructCardInfo` | Empty; the static initialiser calls it for `gOv006_CardInfo` | sure |
| `func_ov006_021c6960` | `Ov006_DestroyCardInfo` | Empty; registered as the destructor | sure |
| `func_ov006_021c6964` | `Ov006_InitCardInfo` | Clears 0x38 bytes | sure |
| `func_ov006_021c6990` | `Ov006_FinishCardInfo` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021c6998` | `Ov006_UpdateCardInfo` | Gives the card to the functions of main that show a card with its text | sure |
| `func_ov006_021c6a3c` | `Ov006_DrawCardInfo` | Calls the draw function of that part of main | sure |
| `func_ov006_021c6a58` | `Ov006_ShowCardInfo` | Opens or closes the script with the picture of the card | sure |
| `func_ov006_021c6b2c` | `Ov006_IsCardInfoShown` | Returns that member | sure |
| `func_ov006_021c6b34` | `Ov006_SetInfoCard` | Writes the path /card128/%04d of the card | sure |
| `func_ov006_021c6bac` | `Ov006_SetInfoUnknown` | Path 0 is taken for the picture and a part of the text stays away; the list page sets it for cards that the player does not have | sure |
| `func_ov006_021c6bc0` | `Ov006_SetInfoSecondView` | Stores the second view, as `Ov006_SetModelSecondView` does for the model | sure |
| `func_ov006_021c6bd4` | `Ov006_IsInfoSecondView` | Returns that member | sure |
| `func_ov006_021c6bdc` | `Ov006_HasMoreCardText` | Calls `func_0202cdf8`; the button for the next page shows only then | sure |
| `func_ov006_021c6be8` | `Ov006_TurnCardTextPage` | Calls `func_0202ce24`; the button for the next page and Y do that | sure |

### The pack on the upper screen

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c6bf8` | `Ov006_ConstructPackInfo` | Empty; the static initialiser calls it for `gOv006_PackInfo` | sure |
| `func_ov006_021c6bfc` | `Ov006_DestroyPackInfo` | Empty; registered as the destructor | sure |
| `func_ov006_021c6c00` | `Ov006_InitPackInfo` | Clears 0x78 bytes | sure |
| `func_ov006_021c6c2c` | `Ov006_FinishPackInfo` | Only returns 1; the scene calls it at its end | sure |
| `func_ov006_021c6c34` | `Ov006_UpdatePackInfo` | Turns the page for Y and counts frames | sure |
| `func_ov006_021c6c78` | `Ov006_DrawPackInfo` | Writes one of six pictures from /Duel2D/page_LR to the map while there is more text | sure |
| `func_ov006_021c6d8c` | `Ov006_ShowPackInfo` | Opens or closes the script and draws or hides the texts | sure |
| `func_ov006_021c6e40` | `Ov006_SetInfoPack` | Writes the path /Pack/pack%02d of the pack and draws its texts | sure |
| `func_ov006_021c6f24` | `Ov006_HasMorePackText` | True while the text has another page | sure |
| `func_ov006_021c6f40` | `Ov006_TurnPackTextPage` | Draws the next page, with a sound | sure |
| `func_ov006_021c6f7c` | `Ov006_SetInfoPercent` | Stores a number that is drawn as a percentage with one more digit | sure |
| `func_ov006_021c6f88` | `Ov006_SetInfoOwned` | Stores a number that is drawn as "%d cards" | sure |
| `func_ov006_021c6f94` | `Ov006_SetInfoAllCards` | Chooses the texts for "All Cards" | sure |
| `func_ov006_021c6fa0` | `Ov006_ShowPackInfoText` | Turns BG2 and BG3 of the main engine on or off | sure |
| `func_ov006_021c6ff8` | `Ov006_InitPackInfoText` | Three text areas and their palettes | sure |
| `func_ov006_021c7110` | `Ov006_DrawInfoPackName` | The name of the pack, or "All Cards" | sure |
| `func_ov006_021c71e0` | `Ov006_DrawInfoPackText` | The text of the pack from `func_0202c46c`, or its next page | sure |
| `func_ov006_021c72c8` | `Ov006_DrawInfoPercent` | Texts 0x1ce to 0x1d0, "%d%% collected" and so on, with a star or "!" at 100 percent | sure |
| `func_ov006_021c74e0` | `Ov006_LoadNextPageSign` | Loads /Duel2D/page_LR | sure |

### The menu

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c7554` | `Ov006_ConstructPopup` | Empty; the static initialiser calls it for the menu's structure | sure |
| `func_ov006_021c7558` | `Ov006_DestroyPopup` | Empty; registered as the destructor | sure |
| `func_ov006_021c755c` | `Ov006_InitPopup` | Clears 0x120 bytes | sure |
| `func_ov006_021c757c` | `Ov006_FinishPopup` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021c7584` | `Ov006_UpdatePopup` | Pen and keys move a cursor over columns and rows; A, B or a touch end with a choice or -1 | sure |
| `func_ov006_021c7964` | `Ov006_OpenPopup` | Takes one of 30 tables, draws the window and opens a script | sure |
| `func_ov006_021c7d08` | `Ov006_ClosePopup` | Closes the script, turns two layers off and frees the map | sure |
| `func_ov006_021c7d60` | `Ov006_PlacePopup` | Keeps the window within the screen and scrolls BG1 and BG2 of the sub engine | sure |
| `func_ov006_021c7edc` | `Ov006_SelectPopupItem` | Looks for an item and moves the cursor there | sure |
| `func_ov006_021c7f5c` | `Ov006_GetIconOfValue` | Searches pairs for the first number and returns the second one, which is a picture | sure |
| `func_ov006_021c8068` | `Ov006_GetValueOfIcon` | The same tables, the other way | sure |
| `func_ov006_021c8174` | `Ov006_SetPopupWindowTiles` | Stores where the window is loaded: the first tile and the palette | sure |
| `func_ov006_021c8184` | `Ov006_SetPopupTextTiles` | The same for the texts | sure |
| `func_ov006_021c8194` | `Ov006_SetPopupList` | Stores the list and its view, from which the sections come | sure |
| `func_ov006_021c81a4` | `Ov006_SetPopupCard` | Stores the card, its mark, and whether there are related cards | sure |
| `func_ov006_021c81c0` | `Ov006_ShowPopupWindow` | Turns BG1 of the sub engine on or off | sure |
| `func_ov006_021c821c` | `Ov006_ShowPopupText` | Turns BG2 of the sub engine on or off | sure |
| `func_ov006_021c8278` | `Ov006_InitPopupWindow` | Sets up BG1 of the sub engine | sure |
| `func_ov006_021c82ac` | `Ov006_DrawPopupSections` | Asks for the start of the section of each item, and draws letters, points or levels | sure |
| `func_ov006_021c8b74` | `Ov006_DrawPopupWindow` | Puts a window of the right size together from the map of the file | sure |
| `func_ov006_021c8e98` | `Ov006_LoadPopupWindow` | Loads /trunk/pulldown or /trunk/pulldown_jump | sure |
| `func_ov006_021c8fa0` | `Ov006_UpdatePopupCursor` | One sprite at the chosen item | sure |
| `func_ov006_021c9030` | `Ov006_UpdatePopupItems` | 35 sprites with the icons of the items | sure |
| `func_ov006_021c91e0` | `Ov006_DrawPopupHelp` | Texts such as "To Deck", "Related Cards" or "To %s" with the first card of the section | sure |
| `func_ov006_021c9bc8` | `Ov006_FindTouchedPopupItem` | Compares a point with the items, 20 pixels each | sure |
| `func_ov006_021c9c54` | `Ov006_GetPopupItem` | Reads the table of the menu, and adds the related cards and the mark | sure |
| `func_ov006_021c9d00` | `Ov006_GetPopupChoice` | The item, or for a menu to jump the section, if it has a card | sure |

### The dialog

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021c9ecc` | `Ov006_ConstructDialog` | Empty; the static initialiser calls it for `gOv006_Dialog` | sure |
| `func_ov006_021c9ed0` | `Ov006_DestroyDialog` | Empty; registered as the destructor | sure |
| `func_ov006_021c9ed4` | `Ov006_InitDialog` | Clears 0x8c bytes | sure |
| `func_ov006_021c9ef4` | `Ov006_FinishDialog` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021c9efc` | `Ov006_UpdateDialog` | Pen and keys on "YES", "NO" or "OK"; ends with the button, with -1 for B, or after a time | sure |
| `func_ov006_021ca264` | `Ov006_OpenDialog` | Takes one of 29 layouts, draws the window and the texts, and opens the script of the buttons | sure |
| `func_ov006_021ca3a0` | `Ov006_CloseDialog` | Closes the script and turns the two layers off | sure |
| `func_ov006_021ca3e0` | `Ov006_SetDialogWindowTiles` | Stores where the window is loaded: the first tile and the palette | sure |
| `func_ov006_021ca3f0` | `Ov006_SetDialogTextTiles` | The same for the texts | sure |
| `func_ov006_021ca400` | `Ov006_ShowDialogWindow` | Turns BG1 of the sub engine on or off | sure |
| `func_ov006_021ca45c` | `Ov006_ShowDialogText` | Turns BG2 of the sub engine on or off | sure |
| `func_ov006_021ca4b8` | `Ov006_InitDialogWindow` | Sets up BG1 of the sub engine and scrolls it to the middle | sure |
| `func_ov006_021ca518` | `Ov006_InitDialogText` | The same for BG2 | sure |
| `func_ov006_021ca570` | `Ov006_DrawDialogWindow` | Writes a map of nine tiles | sure |
| `func_ov006_021ca678` | `Ov006_LoadDialogWindow` | Loads /Common/dialog_base01 | sure |
| `func_ov006_021ca6f4` | `Ov006_DrawDialogTexts` | Texts 1118 to 1197, some with a card or a recipe, and the names of the buttons | sure |
| `func_ov006_021caa64` | `Ov006_UpdateDialogButtons` | Two sprites with three pictures: plain, chosen, pressed | sure |
| `func_ov006_021cab6c` | `Ov006_FindTouchedDialogButton` | Compares a point with the buttons | sure |

### The card on the pen

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021cac08` | `Ov006_ConstructDrag` | Empty; the static initialiser calls it for `gOv006_Drag` | sure |
| `func_ov006_021cac0c` | `Ov006_DestroyDrag` | Empty; registered as the destructor | sure |
| `func_ov006_021cac10` | `Ov006_InitDrag` | Clears 0x2c bytes | sure |
| `func_ov006_021cac30` | `Ov006_FinishDrag` | Only returns 1; the scenes call it at their end | sure |
| `func_ov006_021cac38` | `Ov006_UpdateDrag` | Scrolls the layer with the pen until it is let go | sure |
| `func_ov006_021cad34` | `Ov006_StartDrag` | Stores the place, the card and the pen, and shows the layer | sure |
| `func_ov006_021cada4` | `Ov006_StopDrag` | Turns the layer off | sure |
| `func_ov006_021cadbc` | `Ov006_SetDragSource` | Stores the list and its view. No reader found | sure |
| `func_ov006_021cadc8` | `Ov006_ShowDrag` | Turns BG2 of the sub engine on or off | sure |
| `func_ov006_021cae24` | `Ov006_InitDragLayer` | Sets up BG2 with 256 colours | sure |
| `func_ov006_021caea8` | `Ov006_DrawDraggedCard` | Copies the small picture of the card from its file to the layer | sure |

### Glyphs

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov006_021cb028` | `Ov006_ConstructGlyphs` | Empty; the static initialiser calls it for `gOv006_Glyphs` | sure |
| `func_ov006_021cb02c` | `Ov006_DestroyGlyphs` | Empty; registered as the destructor | sure |
| `func_ov006_021cb030` | `Ov006_LoadGlyphs` | Loads five files with digits, limits and the frame of the texts in a menu | sure |
| `func_ov006_021cb0a0` | `Ov006_FreeGlyphs` | Frees the five files | sure |
| `func_ov006_021cb0d8` | `Ov006_SetGlyphTarget` | Copies the state of a text area and the address of its tiles | sure |
| `func_ov006_021cb14c` | `Ov006_SetGlyphColour` | Stores the colour that replaces 15 | sure |
| `func_ov006_021cb158` | `Ov006_DrawGlyph` | Copies 8 x 8 pixels with 16 colours to any place of the area | sure |

## Data

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov006_021cb2d8` | `gOv006_SpellOrder` | The place of each spell icon when cards are sorted; used by `Ov006_CompareCards` and `Ov006_CompareCardsKnownFirst` | sure |
| `data_ov006_021cb2f4` | `gOv006_TrapOrder` | The place of each trap icon when cards are sorted; used by `Ov006_CompareCards` and `Ov006_CompareCardsKnownFirst` | sure |
| `data_ov006_021cb310` | `gOv006_SpellSections` | The section of each spell icon: the same numbers as SpellOrder; used by `Ov006_IndexSections` and `Ov006_PassesFilters` | sure |
| `data_ov006_021cb32c` | `gOv006_TrapSections` | The section of each trap icon: the same numbers as TrapOrder; used by `Ov006_IndexSections` and `Ov006_PassesFilters` | sure |
| `data_ov006_021cb348` | `gOv006_AttributeOrder` | The place of each attribute when cards are sorted; used by `Ov006_CompareCards` and `Ov006_CompareCardsKnownFirst` | sure |
| `data_ov006_021cb370` | `gOv006_TypeOrder` | The place of each type when cards are sorted; used by `Ov006_CompareCards` and `Ov006_CompareCardsKnownFirst` | sure |
| `data_ov006_021cb3d4` | `gOv006_PointsSections` | 28 ranges of attack or defence, the first one for "?"; searched with bsearch; used by `Ov006_GetPointsSection` | sure |
| `data_ov006_021cb444` | `gOv006_LetterSections` | The section of each Japanese letter; the fourth pointer of LetterTables; used by `gOv006_LetterTables` | sure |
| `data_ov006_021cb4f8` | `gOv006_AsciiSections` | The section of a letter of the other languages: A and a give the same number; used by `Ov006_GetLetterSection` | sure |
| `data_ov006_021cb5f4` | `gOv006_SpellTrapIconNames` | Pointers to the icon part of icon16_%s; entry 0 is part of the scroll bar areas before it; used by `Ov006_LoadSpellTrapIcon` | sure |
| `data_ov006_021cb60c` | `gOv006_AttributeIconNames` | Pointers to the attribute part of attr16_%s; used by `Ov006_LoadAttributeIcon` | sure |
| `data_ov006_021cb634` | `gOv006_ListScrollBarAreas` | Five areas for the scroll bar of overlay 5: track, two arrows, thumb at the lowest and at the highest value; used by `Ov006_SetUpListScrollBar` | sure |
| `data_ov006_021cb65c` | `gOv006_RelatedScrollBarAreas` | Five areas for the scroll bar of overlay 5: track, two arrows, thumb at the lowest and at the highest value; used by `Ov006_SetUpListScrollBar` | sure |
| `data_ov006_021cb680` | `gOv006_TypeIconNames` | Pointers to the type part of type16_%s; entry 0 is not a pointer; used by `Ov006_LoadTypeIcon` | sure |
| `data_ov006_021cb6d8` | `gOv006_RecipeTabPalette` | A ramp of 16 colours for the first tab, loaded for its text; used by `Ov006_InitRecipeListText` | sure |
| `data_ov006_021cb6f8` | `gOv006_MenuHelpPalette` | A ramp of 16 colours for the help below it, loaded for its text; used by `Ov006_InitRecipeMenuText` | sure |
| `data_ov006_021cb718` | `gOv006_RecipeTitlePalette` | A ramp of 16 colours for the title of the page, loaded for its text; used by `Ov006_InitRecipeListText` | sure |
| `data_ov006_021cb738` | `gOv006_RecipeNamesPalette` | A ramp of 16 colours for the names of the recipes, loaded for its text; used by `Ov006_InitRecipeListText` | sure |
| `data_ov006_021cb758` | `gOv006_RecipeSecondTabPalette` | A ramp of 16 colours for the second tab, loaded for its text; used by `Ov006_InitRecipeListText` | sure |
| `data_ov006_021cb778` | `gOv006_MenuTitlePalette` | A ramp of 16 colours for the title of the deck menu, loaded for its text; used by `Ov006_InitRecipeMenuText` | sure |
| `data_ov006_021cb798` | `gOv006_RecipeLightPalette` | A ramp of 16 colours for the names on the light ground, on both recipe pages, loaded for its text; used by `Ov006_InitRecipeMenuText` and `Ov006_InitRecipeListText` | sure |
| `data_ov006_021cb7b8` | `gOv006_RecipeScrollBarAreas` | Five areas for the scroll bar of overlay 5: track, two arrows, thumb at the lowest and at the highest value; used by `Ov006_SetUpRecipeScrollBar` | sure |
| `data_ov006_021cb7e0` | `gOv006_PackTitlePalette` | A ramp of 16 colours for the title of the page, loaded for its text; used by `Ov006_InitPackText` | sure |
| `data_ov006_021cb800` | `gOv006_PackNamesPalette` | A ramp of 16 colours for the names of the packs, loaded for its text; used by `Ov006_InitPackText` | sure |
| `data_ov006_021cb820` | `gOv006_PackScrollBarAreas` | Five areas for the scroll bar of overlay 5: track, two arrows, thumb at the lowest and at the highest value; used by `Ov006_SetUpPackScrollBar` | sure |
| `data_ov006_021cb848` | `gOv006_PageSignFrames` | The picture of the sign for the next page, for each of 20 frames; used by `Ov006_DrawPackInfo` | sure |
| `data_ov006_021cbac0` | `gOv006_DeckEditSteps` | The steps of the scene デッキ編成, functions, 0 at the end; used by `Ov006_RunDeckEditScene` and `Ov006_RunWifiDeckEditScene` | sure |
| `data_ov006_021cbb08` | `gOv006_SideExchangeSteps` | The steps of the scene サイド交換, functions, 0 at the end; used by `Ov006_RunSideExchangeScene` | sure |
| `data_ov006_021cbb20` | `gOv006_TradeListSteps` | The steps of the scene トレード候補, functions, 0 at the end; used by `Ov006_RunTradeListScene` | sure |
| `data_ov006_021cbb38` | `gOv006_DeckTuneSteps` | The steps of the scene デッキチューン, functions, 0 at the end; used by `Ov006_RunDeckTuneScene` | sure |
| `data_ov006_021cbb50` | `gOv006_RecipeViewSteps` | The steps of the scene レシピビュー, functions, 0 at the end; used by `Ov006_RunRecipeViewScene` and 2 more | sure |
| `data_ov006_021cbb74` | `gOv006_LimitListSteps` | The steps of the scene 制限リスト, functions, 0 at the end; used by `Ov006_RunLimitListScene` | sure |
| `data_ov006_021cbb8c` | `gOv006_CardListSteps` | The steps of the scene カードリスト, functions, 0 at the end; used by `Ov006_RunCardListScene` | sure |
| `data_ov006_021cbbb0` | `gOv006_ClearSaveSteps` | The steps of the scene クリア時セーブ, functions, 0 at the end; used by `Ov006_RunClearSaveScene` | sure |
| `data_ov006_021cbbc8` | `gOv006_LetterTables` | Four pointers to the tables for letters; used by `Ov006_GetLetterSection` and `Ov006_PrintWideNumber` | sure |
| `data_ov006_021cbbd8` | `gOv006_WideDigits` | Shift-JIS of the wide digits 0 to 9; used by `gOv006_LetterTables` | sure |
| `data_ov006_021cbbf0` | `gOv006_Letters` | Japanese letters in Shift-JIS, with the small ones and those with marks; used by `gOv006_LetterTables` | sure |
| `data_ov006_021cbd54` | `gOv006_PlainLetters` | For each of Letters the plain one; used by `gOv006_LetterTables` | sure |
| `data_ov006_021cbeb8` | `gOv006_PathDeckSS9801` | "/deck/SS9801.ydc"; used by `Ov006_InitStoreForDeckTune` | sure |
| `data_ov006_021cbecc` | `gOv006_PathDeckSS9802` | "/deck/SS9802.ydc"; used by `Ov006_InitStoreForDeckTune` | sure |
| `data_ov006_021cbee0` | `gOv006_PathReadingIndex` | "/bin/CARD_Indx_R.bin"; used by `Ov006_LoadReadings` | sure |
| `data_ov006_021cbef8` | `gOv006_PathReadings` | "/bin/CARD_Name_R.bin"; used by `Ov006_LoadReadings` | sure |
| `data_ov006_021cbf10` | `gOv006_PathGenres` | "/bin/CARD_Genre.bin"; used by `Ov006_LoadGenres` | sure |
| `data_ov006_021cbf24` | `gOv006_NumberFormat` | "%d"; used by `Ov006_PrintNumber` | sure |
| `data_ov006_021cbf28` | `gOv006_IconGod` | "god"; used by `gOv006_AttributeIconNames` and `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf2c` | `gOv006_IconDino` | "dino"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf34` | `gOv006_IconFire` | "fire"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbf3c` | `gOv006_IconRock` | "rock"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf44` | `gOv006_IconFish` | "fish"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf4c` | `gOv006_IconTrap` | "trap"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbf54` | `gOv006_IconBird` | "bird"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf5c` | `gOv006_IconWind` | "wind"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbf64` | `gOv006_IconDark` | "dark"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbf6c` | `gOv006_IconAqua` | "aqua"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf74` | `gOv006_IconAngel` | "angel"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf7c` | `gOv006_IconDevil` | "devil"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbf84` | `gOv006_IconField` | "field"; used by `gOv006_SpellTrapIconNames` | sure |
| `data_ov006_021cbf8c` | `gOv006_IconLight` | "light"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbf94` | `gOv006_IconEquip` | "equip"; used by `gOv006_SpellTrapIconNames` | sure |
| `data_ov006_021cbf9c` | `gOv006_IconEarth` | "earth"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbfa4` | `gOv006_IconPlant` | "plant"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfac` | `gOv006_IconFrame` | "frame"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfb4` | `gOv006_IconWater` | "water"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbfbc` | `gOv006_IconBeast` | "beast"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfc4` | `gOv006_IconQuick` | "quick"; used by `gOv006_SpellTrapIconNames` | sure |
| `data_ov006_021cbfcc` | `gOv006_IconMagic` | "magic"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cbfd4` | `gOv006_IconDragon` | "dragon"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfdc` | `gOv006_IconUndead` | "undead"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfe4` | `gOv006_IconKairyu` | "kairyu"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbfec` | `gOv006_IconWizard` | "wizard"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbff4` | `gOv006_IconInsect` | "insect"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cbffc` | `gOv006_IconRitual` | "ritual"; used by `gOv006_AttributeIconNames` | sure |
| `data_ov006_021cc004` | `gOv006_IconBeastw` | "beastw"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cc00c` | `gOv006_IconCounter` | "counter"; used by `gOv006_SpellTrapIconNames` | sure |
| `data_ov006_021cc014` | `gOv006_IconWarrior` | "warrior"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cc01c` | `gOv006_IconMachine` | "machine"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cc024` | `gOv006_IconThunder` | "thunder"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cc02c` | `gOv006_IconReptile` | "reptile"; used by `gOv006_TypeIconNames` | sure |
| `data_ov006_021cc034` | `gOv006_ListArea` | The rectangle of the list on the page, 0, 30 to 255, 165; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc03c` | `gOv006_CopyMarksDeckEdit` | Where the small cards of each list begin at the bottom, in deck building and deck tuning; used by `Ov006_UpdateListIcons` and `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc050` | `gOv006_CopyMarksSideExchange` | Where the small cards of each list begin at the bottom, in the exchange with the side deck; used by `Ov006_UpdateListIcons` and `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc064` | `gOv006_CopyMarksTradeList` | Where the small cards of each list begin at the bottom, in the cards for a trade; used by `Ov006_UpdateListIcons` and `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc078` | `gOv006_CopyMarksRecipe` | Where the small cards of each list begin at the bottom, in the cards of a recipe; used by `Ov006_UpdateListIcons` and `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc08c` | `gOv006_ListCountsDeckEdit` | Where the number of cards of each list is drawn, in deck building and deck tuning; used by `Ov006_DrawListCounts` | sure |
| `data_ov006_021cc0a0` | `gOv006_ListCountsSideExchange` | Where the number of cards of each list is drawn, in the exchange with the side deck; used by `Ov006_DrawListCounts` | sure |
| `data_ov006_021cc0b4` | `gOv006_ListCountsTradeList` | Where the number of cards of each list is drawn, in the cards for a trade; used by `Ov006_DrawListCounts` | sure |
| `data_ov006_021cc0c8` | `gOv006_ListCountsRecipe` | Where the number of cards of each list is drawn, in the cards of a recipe; used by `Ov006_DrawListCounts` | sure |
| `data_ov006_021cc0dc` | `gOv006_PopupPlacesOther` | Where the menu of a button opens, in the modes with few buttons; used by `Ov006_OpenListMenu` | sure |
| `data_ov006_021cc0f4` | `gOv006_MenuItemsOther` | Places for the cursor in the row of buttons, and the button of each, in the modes with few buttons; used by `Ov006_UpdateListInput` and 2 more | sure |
| `data_ov006_021cc118` | `gOv006_KindCounts` | Where the number of cards of each kind is drawn; used by `Ov006_DrawKindCounts` | sure |
| `data_ov006_021cc13c` | `gOv006_FramePictures` | The small card for each frame; used by `Ov006_UpdateListIcons` | sure |
| `data_ov006_021cc164` | `gOv006_TouchAreasSideExchange` | The areas for the pen and the button of each, in the exchange with the side deck; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc1b8` | `gOv006_TouchAreasCardList` | The areas for the pen and the button of each, in the card list; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc20c` | `gOv006_KindCountsHidden` | Lists and kinds for which no number is drawn; used by `Ov006_DrawKindCounts` | sure |
| `data_ov006_021cc268` | `gOv006_TouchAreasRecipe` | The areas for the pen and the button of each, in the cards of a recipe; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc2c8` | `gOv006_TouchAreasRelated` | The areas for the pen and the button of each, in deck building with the related cards on the page; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc334` | `gOv006_TouchAreasLimitList` | The areas for the pen and the button of each, in the limited cards; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc3a0` | `gOv006_PopupPlacesDeckEdit` | Where the menu of a button opens, in deck building and deck tuning; used by `Ov006_OpenListMenu` | sure |
| `data_ov006_021cc40c` | `gOv006_PopupPlacesTradeList` | Where the menu of a button opens, in the cards for a trade; used by `Ov006_OpenListMenu` | sure |
| `data_ov006_021cc478` | `gOv006_MenuItemsTradeList` | Places for the cursor in the row of buttons, and the button of each, in the cards for a trade; used by `Ov006_UpdateListInput` and 2 more | sure |
| `data_ov006_021cc4fc` | `gOv006_TimeSprites` | Four sprites for the time, a sign and two digits for the difference; used by `Ov006_UpdateTimeAndDifference` | sure |
| `data_ov006_021cc588` | `gOv006_MenuItemsDeckEdit` | Places for the cursor in the row of buttons, and the button of each, in deck building and deck tuning; used by `Ov006_UpdateListInput` and 2 more | sure |
| `data_ov006_021cc618` | `gOv006_TouchAreasTradeList` | The areas for the pen and the button of each, in the cards for a trade; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021cc6cc` | `gOv006_ListIconsDeckEdit` | The icons on the buttons, two for each filter, and nine for the small cards, in deck building and deck tuning; used by `Ov006_UpdateListIcons` | sure |
| `data_ov006_021cc7f8` | `gOv006_ListIconsTradeList` | The icons on the buttons, two for each filter, and nine for the small cards, in the cards for a trade; used by `Ov006_UpdateListIcons` | sure |
| `data_ov006_021cc924` | `gOv006_ListIconsOther` | The icons on the buttons, two for each filter, and nine for the small cards, in the modes with few buttons; used by `Ov006_UpdateListIcons` | sure |
| `data_ov006_021cca50` | `gOv006_TouchAreasDeckEdit` | The areas for the pen and the button of each, in deck building and deck tuning; used by `Ov006_FindTouchedInList` | sure |
| `data_ov006_021ccb88` | `gOv006_ButtonsDeckEdit` | The 32 buttons: place, order and pictures of each, in deck building and deck tuning; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cce08` | `gOv006_ButtonsRelated` | The 32 buttons: place, order and pictures of each, in deck building with the related cards on the page; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cd088` | `gOv006_ButtonsSideExchange` | The 32 buttons: place, order and pictures of each, in the exchange with the side deck; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cd308` | `gOv006_ButtonsTradeList` | The 32 buttons: place, order and pictures of each, in the cards for a trade; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cd588` | `gOv006_ButtonsRecipe` | The 32 buttons: place, order and pictures of each, in the cards of a recipe; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cd808` | `gOv006_ButtonsLimitList` | The 32 buttons: place, order and pictures of each, in the limited cards; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cda88` | `gOv006_ButtonsCardList` | The 32 buttons: place, order and pictures of each, in the card list; used by `Ov006_UpdateListButtons` | sure |
| `data_ov006_021cdd08` | `gOv006_IconPermanent` | "permanent"; used by `gOv006_SpellTrapIconNames` | sure |
| `data_ov006_021cdd14` | `gOv006_PathSmallCard` | "/card24/%04d.5bg"; used by `Ov006_UpdateListCards` | sure |
| `data_ov006_021cdd28` | `gOv006_FormatTwoTexts` | "%s%s"; used by `Ov006_DrawCardPack` | sure |
| `data_ov006_021cdd30` | `gOv006_PathInfoIcons` | "/trunk/info_icon.LZ5bg"; used by `Ov006_LoadListIcons` | sure |
| `data_ov006_021cdd48` | `gOv006_PathInfoNumbers` | "/trunk/info_num.LZ5bg"; used by `Ov006_LoadListIcons` | sure |
| `data_ov006_021cdd60` | `gOv006_PathInfoLimits` | "/trunk/info_limit.LZ5bg"; used by `Ov006_LoadListIcons` | sure |
| `data_ov006_021cdd78` | `gOv006_PathAttributeIcon` | "/duel2d/attr16_%s.LZ5bg"; used by `Ov006_LoadAttributeIcon` | sure |
| `data_ov006_021cdd90` | `gOv006_PathTypeIcon` | "/duel2d/type16_%s.LZ5bg"; used by `Ov006_LoadTypeIcon` | sure |
| `data_ov006_021cdda8` | `gOv006_PathSpellTrapIcon` | "/duel2d/icon16_%s.LZ5bg"; used by `Ov006_LoadSpellTrapIcon` | sure |
| `data_ov006_021cddc0` | `gOv006_PathModelBackground` | "/trunk/detail_base02.LZ5bg"; used by `Ov006_LoadModelBackground` | sure |
| `data_ov006_021cdddc` | `gOv006_RecipeMenuTexts` | Text numbers of the help for the eight buttons; used by `Ov006_DrawRecipeMenuHelp` | sure |
| `data_ov006_021cddec` | `gOv006_RecipeMenuPalettes` | The palette for the picture on each button; used by `Ov006_UpdateRecipeMenuButtons` | sure |
| `data_ov006_021cddfc` | `gOv006_RecipeListTouchAreas` | The areas of the two buttons on the page of recipes; used by `Ov006_FindTouchedInRecipeList` | sure |
| `data_ov006_021cde14` | `gOv006_RecipeTabTouchAreas` | The areas of the two tabs, own and sample recipes; used by `Ov006_FindTouchedInRecipeList` | sure |
| `data_ov006_021cde2c` | `gOv006_RecipePageKinds` | What the page shows and its title, for each purpose: save, read, delete, ...; used by `Ov006_OpenRecipeList` and 6 more | sure |
| `data_ov006_021cde48` | `gOv006_RecipeMenuTouchAreas` | The areas of the eight buttons of the deck menu; used by `Ov006_FindTouchedInRecipeMenu` | sure |
| `data_ov006_021cdea8` | `gOv006_RecipeListButtons` | The buttons of the page of recipes; used by `Ov006_UpdateRecipeButtons` | sure |
| `data_ov006_021cdf88` | `gOv006_RecipeMenuButtons` | The buttons of the deck menu, with the neighbours for the cursor; used by `Ov006_UpdateRecipeMenu` and 2 more | sure |
| `data_ov006_021ce068` | `gOv006_PathRecipeCard` | "/card24/%04d.5bg"; used by `Ov006_UpdateRecipeCards` | sure |
| `data_ov006_021ce07c` | `gOv006_FormatRecipeSource` | "%s%s"; used by `Ov006_DrawRecipeSource` | sure |
| `data_ov006_021ce084` | `gOv006_PackPageTouchAreas` | The areas of the buttons of the pack page; used by `Ov006_FindTouchedInPackPage` | sure |
| `data_ov006_021ce0a8` | `gOv006_PackPageButtons` | The buttons of the pack page; used by `Ov006_UpdatePackButtons` | sure |
| `data_ov006_021ce16c` | `gOv006_PathPackBackground` | "/trunk/detail_base02.LZ5bg"; used by `Ov006_LoadPackBackground` | sure |
| `data_ov006_021ce188` | `gOv006_PathCardPicture` | "/card128/%04d.5tx"; used by `Ov006_SetInfoCard` | sure |
| `data_ov006_021ce19c` | `gOv006_PathPackPicture` | "/Pack/pack%02d.5tx"; used by `Ov006_SetInfoPack` | sure |
| `data_ov006_021ce1b0` | `gOv006_PathPackPictureE` | "/Pack/pack%02d_e.5tx"; used by `Ov006_SetInfoPack` | sure |
| `data_ov006_021ce1c8` | `gOv006_StarText` | A star (Shift-JIS), behind 100 percent in Japanese; used by `Ov006_DrawInfoPercent` | sure |
| `data_ov006_021ce1cc` | `gOv006_ExclamationText` | "!", behind 100 percent in the other languages; used by `Ov006_DrawInfoPercent` | sure |
| `data_ov006_021ce1d0` | `gOv006_PathPageSign` | "/Duel2D/page_LR.LZ5bg"; used by `Ov006_LoadNextPageSign` | sure |
| `data_ov006_021ce1e8` | `gOv006_ExchangeDeckCardItems` | The items of MENU_EXCHANGE_DECK_CARD | sure |
| `data_ov006_021ce1ea` | `gOv006_TradeCardTexts` | The text numbers of the help of MENU_TRADE_CARD | sure |
| `data_ov006_021ce1ec` | `gOv006_FusionCardTexts` | The text numbers of the help of MENU_FUSION_CARD | sure |
| `data_ov006_021ce1ee` | `gOv006_ExchangeDeckCardTexts` | The text numbers of the help of MENU_EXCHANGE_DECK_CARD | sure |
| `data_ov006_021ce1f0` | `gOv006_ExchangeSideCardTexts` | The text numbers of the help of MENU_EXCHANGE_SIDE_CARD | sure |
| `data_ov006_021ce1f2` | `gOv006_TrunkFusionCardTexts` | The text numbers of the help of MENU_TRUNK_FUSION_CARD | sure |
| `data_ov006_021ce1f4` | `gOv006_ExchangeSideCardItems` | The items of MENU_EXCHANGE_SIDE_CARD | sure |
| `data_ov006_021ce1f6` | `gOv006_MissingCardTexts` | The text numbers of the help of MENU_MISSING_CARD | sure |
| `data_ov006_021ce1f8` | `gOv006_TrunkTradeCardTexts` | The text numbers of the help of MENU_TRUNK_TRADE_CARD | sure |
| `data_ov006_021ce1fa` | `gOv006_MissingCardItems` | The items of MENU_MISSING_CARD | sure |
| `data_ov006_021ce1fc` | `gOv006_TrunkFusionCardItems` | The items of MENU_TRUNK_FUSION_CARD | sure |
| `data_ov006_021ce1fe` | `gOv006_TrunkTradeCardItems` | The items of MENU_TRUNK_TRADE_CARD | sure |
| `data_ov006_021ce200` | `gOv006_SideCardItems` | The items of MENU_SIDE_CARD | sure |
| `data_ov006_021ce204` | `gOv006_DeckCardTexts` | The text numbers of the help of MENU_DECK_CARD | sure |
| `data_ov006_021ce208` | `gOv006_SideCardTexts` | The text numbers of the help of MENU_SIDE_CARD | sure |
| `data_ov006_021ce20c` | `gOv006_DeckCardItems` | The items of MENU_DECK_CARD | sure |
| `data_ov006_021ce210` | `gOv006_TrunkCardItems` | The items of MENU_TRUNK_CARD | sure |
| `data_ov006_021ce214` | `gOv006_TrunkCardTexts` | The text numbers of the help of MENU_TRUNK_CARD | sure |
| `data_ov006_021ce218` | `gOv006_NewJumpItems` | The items of MENU_JUMP_NEW | sure |
| `data_ov006_021ce21c` | `gOv006_MarkItems` | The items of MENU_MARK | sure |
| `data_ov006_021ce222` | `gOv006_MoveItems` | The items of MENU_MOVE | sure |
| `data_ov006_021ce228` | `gOv006_MarkTexts` | The text numbers of the help of MENU_MARK | sure |
| `data_ov006_021ce22e` | `gOv006_MoveTexts` | The text numbers of the help of MENU_MOVE | sure |
| `data_ov006_021ce234` | `gOv006_RelatedFusionCardItems` | The items of MENU_RELATED_FUSION_CARD | sure |
| `data_ov006_021ce23c` | `gOv006_RelatedFusionCardTexts` | The text numbers of the help of MENU_RELATED_FUSION_CARD | sure |
| `data_ov006_021ce244` | `gOv006_LevelItems` | The items of MENU_LEVEL | sure |
| `data_ov006_021ce24c` | `gOv006_LimitJumpItems` | The items of MENU_JUMP_LIMIT | sure |
| `data_ov006_021ce254` | `gOv006_LevelTexts` | The text numbers of the help of MENU_LEVEL | sure |
| `data_ov006_021ce25c` | `gOv006_FrameJumpItems` | The items of MENU_JUMP_FRAME | sure |
| `data_ov006_021ce268` | `gOv006_AttributeJumpItems` | The items of MENU_JUMP_ATTRIBUTE | sure |
| `data_ov006_021ce274` | `gOv006_MarkIcons` | Pairs of a value and its icon in the menu, by mark; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce280` | `gOv006_AttributeTexts` | The text numbers of the help of MENU_ATTRIBUTE | sure |
| `data_ov006_021ce28e` | `gOv006_AttributeItems` | The items of MENU_ATTRIBUTE | sure |
| `data_ov006_021ce29c` | `gOv006_LevelIcons` | Pairs of a value and its icon in the menu, by level; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce2ac` | `gOv006_LimitIcons` | Pairs of a value and its icon in the menu, by limit; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce2bc` | `gOv006_RelatedCardItems` | The items of MENU_RELATED_CARD | sure |
| `data_ov006_021ce2ce` | `gOv006_RelatedCardTexts` | The text numbers of the help of MENU_RELATED_CARD | sure |
| `data_ov006_021ce2e0` | `gOv006_SpellTrapJumpItems` | The items of MENU_JUMP_ICON | sure |
| `data_ov006_021ce2f2` | `gOv006_SortItems` | The items of MENU_SORT | sure |
| `data_ov006_021ce306` | `gOv006_FrameItems` | The items of MENU_FRAME | sure |
| `data_ov006_021ce31a` | `gOv006_SortTexts` | The text numbers of the help of MENU_SORT | sure |
| `data_ov006_021ce32e` | `gOv006_FrameTexts` | The text numbers of the help of MENU_FRAME | sure |
| `data_ov006_021ce342` | `gOv006_SpellTrapTexts` | The text numbers of the help of MENU_ICON | sure |
| `data_ov006_021ce35a` | `gOv006_SpellTrapItems` | The items of MENU_ICON | sure |
| `data_ov006_021ce372` | `gOv006_LevelJumpItems` | The items of MENU_JUMP_LEVEL | sure |
| `data_ov006_021ce38a` | `gOv006_FrameIcons` | Pairs of a value and its icon in the menu, by frame; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce3ae` | `gOv006_SpellTrapIcons` | Pairs of a value and its icon in the menu, by spell or trap icon; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce3d6` | `gOv006_AttributeIcons` | Pairs of a value and its icon in the menu, by attribute; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce3fe` | `gOv006_SortIcons` | Pairs of a value and its icon in the menu, by order; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce426` | `gOv006_TypeTexts` | The text numbers of the help of MENU_TYPE | sure |
| `data_ov006_021ce450` | `gOv006_TypeItems` | The items of MENU_TYPE | sure |
| `data_ov006_021ce47a` | `gOv006_TypeJumpItems` | The items of MENU_JUMP_TYPE | sure |
| `data_ov006_021ce4a4` | `gOv006_PointsJumpNumbers` | The numbers that the menu for points shows; used by `Ov006_DrawPopupSections` | sure |
| `data_ov006_021ce4e0` | `gOv006_GenreTexts` | The text numbers of the help of MENU_GENRE | sure |
| `data_ov006_021ce526` | `gOv006_GenreItems` | The items of MENU_GENRE | sure |
| `data_ov006_021ce56c` | `gOv006_TypeIcons` | Pairs of a value and its icon in the menu, by type; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce5c4` | `gOv006_GenreIcons` | Pairs of a value and its icon in the menu, by genre; used by `Ov006_GetIconOfValue` and `Ov006_GetValueOfIcon` | sure |
| `data_ov006_021ce650` | `gOv006_PopupsJapanese` | The 30 menus: icons, size, cursor, items, texts; used by `Ov006_OpenPopup` and 5 more | sure |
| `data_ov006_021ce8a8` | `gOv006_Popups` | The same for the other languages; only the menu for letters differs; used by `Ov006_OpenPopup` and 5 more | sure |
| `data_ov006_021ceb00` | `gOv006_NewJumpSections` | The section of each item of the menu for new cards; used by `Ov006_DrawPopupSections` and `Ov006_GetPopupChoice` | sure |
| `data_ov006_021ceb04` | `gOv006_LevelJumpSections` | The section of each item of the menu for levels; used by `Ov006_DrawPopupSections` and `Ov006_GetPopupChoice` | sure |
| `data_ov006_021ceb10` | `gOv006_LetterJumpAscii` | The letters of the menu for letters; used by `Ov006_DrawPopupSections` and `Ov006_GetPopupChoice` | sure |
| `data_ov006_021ceb2c` | `gOv006_PointsJumpSections` | The section of each item of that menu; used by `Ov006_DrawPopupSections` and `Ov006_GetPopupChoice` | sure |
| `data_ov006_021ceb4c` | `gOv006_LetterJumpKana` | Five rows of ten Shift-JIS entries followed by four zero bytes, used by `Ov006_DrawPopupSections` and `Ov006_GetPopupChoice` | sure |
| `data_ov006_021cebb4` | `gOv006_PathPopupColours` | "/trunk/popup.LZ5bg"; used by `Ov006_DrawPopupSections` | sure |
| `data_ov006_021cebc8` | `gOv006_PathPulldown` | "/trunk/pulldown.LZ5bg"; used by `Ov006_LoadPopupWindow` | sure |
| `data_ov006_021cebe0` | `gOv006_PathPulldownJump` | "/trunk/pulldown_jump.LZ5bg"; used by `Ov006_LoadPopupWindow` | sure |
| `data_ov006_021cebfc` | `gOv006_FormatText` | "%s"; used by `Ov006_DrawPopupHelp` | sure |
| `data_ov006_021cec00` | `gOv006_NewLineText` | A new line between two lines of help; used by `Ov006_DrawPopupHelp` | sure |
| `data_ov006_021cec04` | `gOv006_DialogOkText` | Text number of the button "OK"; used by `Ov006_DrawDialogTexts` | sure |
| `data_ov006_021cec06` | `gOv006_DialogYesNoTexts` | Text numbers of the buttons "Yes" and "No"; used by `Ov006_DrawDialogTexts` | sure |
| `data_ov006_021cec0a` | `gOv006_DialogsJapanese` | The 29 dialogs: buttons, what is in it, size, place, texts; used by `Ov006_UpdateDialog` and 2 more | sure |
| `data_ov006_021cee4e` | `gOv006_Dialogs` | The same for the other languages; used by `Ov006_UpdateDialog` and 2 more | sure |
| `data_ov006_021cf094` | `gOv006_PathDialog` | "/Common/dialog_base01.LZ5bg"; used by `Ov006_LoadDialogWindow` | sure |
| `data_ov006_021cf0b0` | `gOv006_PathGlyphsFrame` | "/trunk/popup.LZ5bg"; used by `gOv006_GlyphPaths` | sure |
| `data_ov006_021cf0c4` | `gOv006_GlyphPaths` | The five files of glyphs; used by `Ov006_LoadGlyphs` | sure |
| `data_ov006_021cf0d8` | `gOv006_PathGlyphsLarge` | "/trunk/info_num.LZ5bg"; used by `gOv006_GlyphPaths` | sure |
| `data_ov006_021cf0f0` | `gOv006_PathGlyphsLimit` | "/trunk/info_limit.LZ5bg"; used by `gOv006_GlyphPaths` | sure |
| `data_ov006_021cf108` | `gOv006_PathGlyphsMedium` | "/trunk/info_num_m.LZ5bg"; used by `gOv006_GlyphPaths` | sure |
| `data_ov006_021cf120` | `gOv006_PathGlyphsSmall` | "/trunk/info_num_s.LZ5bg"; used by `gOv006_GlyphPaths` | sure |
| `data_ov006_021cf140` | `gOv006_DeckEdit` | The state of the scene デッキ編成, first its step; used by `Ov006_RunDeckEditScene` and 22 more | sure |
| `data_ov006_021cf158` | `gOv006_TypedName` | The name that the keyboard of overlay 5 gives back, for the deck or a recipe; used by `Ov006_OpenDeckNameEntry` and 3 more | sure |
| `data_ov006_021cf174` | `gOv006_DeckEditTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitDeckEdit` | sure |
| `data_ov006_021cf1b0` | `gOv006_FontMemory` | 0x80000 bytes for a font: func_0200197c gets the address and the size; one object where four files had parts of it; used by `Ov006_InitDeckEdit` and 11 more | sure |
| `data_ov006_0224f1b0` | `gOv006_SideExchange` | The state of the scene サイド交換, first its step; used by `Ov006_RunSideExchangeScene` and 9 more | sure |
| `data_ov006_0224f1c0` | `gOv006_SideExchangeTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitSideExchange` | sure |
| `data_ov006_0224f1fc` | `gOv006_TradeList` | The state of the scene トレード候補, first its step; used by `Ov006_RunTradeListScene` and 9 more | sure |
| `data_ov006_0224f20c` | `gOv006_TradeListTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitTradeList` | sure |
| `data_ov006_0224f248` | `gOv006_DeckTune` | The state of the scene デッキチューン, first its step; used by `Ov006_RunDeckTuneScene` and 9 more | sure |
| `data_ov006_0224f254` | `gOv006_DeckTuneTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitDeckTune` | sure |
| `data_ov006_0224f290` | `gOv006_RecipeView` | The state of the scene レシピビュー, first its step; used by `Ov006_RunRecipeViewScene` and 14 more | sure |
| `data_ov006_0224f2ac` | `gOv006_RecipeViewTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitRecipeView` | sure |
| `data_ov006_0224f2f4` | `gOv006_LimitListTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitLimitList` | sure |
| `data_ov006_0224f330` | `gOv006_CardList` | The state of the scene カードリスト, first its step; used by `Ov006_RunCardListScene` and 12 more | sure |
| `data_ov006_0224f344` | `gOv006_CardListTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitCardList` | sure |
| `data_ov006_0224f380` | `gOv006_CardListPackTexts` | Given to func_0202c24c, which loads the texts of the packs into it; used by `Ov006_InitCardList` | sure |
| `data_ov006_0224f38c` | `gOv006_ClearSave` | The state of the scene クリア時セーブ, first its step; used by `Ov006_RunClearSaveScene` and 10 more | sure |
| `data_ov006_0224f3a4` | `gOv006_ClearSaveTexts` | Given to func_0202adf8, which keeps the texts of the game in it while the scene runs; used by `Ov006_InitClearSave` | sure |
| `data_ov006_0224f3e0` | `gOv006_Order` | What the comparing functions need: sort keys, filters, the genres; used by `Ov006_FilterList` and 7 more | sure |
| `data_ov006_0224f3e8` | `gOv006_SortOrders` | The order of each list; used by `Ov006_KeepDeck` and 5 more | sure |
| `data_ov006_0224f3f4` | `gOv006_CardStoreDestructor` | 12 bytes that __register_global_object uses for the destructor of CardStore | sure |
| `data_ov006_0224f400` | `gOv006_Filters` | The seven filters of each list; used by `Ov006_KeepDeck` and 5 more | sure |
| `data_ov006_0224f448` | `gOv006_CardStore` | The lists of cards, recipes and tables, 0xca98 bytes; used by `Ov006_InitDeckEdit` and 63 more | sure |
| `data_ov006_0225bee0` | `gOv006_CardLimits` | How many copies of each card a deck may have; used by `Ov006_LoadCardLimits` and 2 more | sure |
| `data_ov006_0225c4d0` | `gOv006_ListPageDestructor` | 12 bytes that __register_global_object uses for the destructor of ListPage | sure |
| `data_ov006_0225c4dc` | `gOv006_ListPage` | The state of the list page, 0x674 bytes; used by `Ov006_OpenDeckEditPage` and 25 more | sure |
| `data_ov006_0225cb50` | `gOv006_ModelViewDestructor` | 12 bytes that __register_global_object uses for the destructor of ModelView | sure |
| `data_ov006_0225cb5c` | `gOv006_ModelView` | The state of the 3D model, 0x20 bytes; used by `Ov006_OpenDeckEditPage` and 27 more | sure |
| `data_ov006_0225cb7c` | `gOv006_RecipePageDestructor` | 12 bytes that __register_global_object uses for the destructor of RecipePage; other code reads the place after it (RecipePagePlace) from its address | sure |
| `data_ov006_0225cb88` | `gOv006_RecipePagePlace` | What stays of the recipe page when it closes: tab, list places; used by `Ov006_InitRecipeView` and 2 more | sure |
| `data_ov006_0225cbb8` | `gOv006_RecipePage` | The state of the recipe page, 0x105c bytes; used by `Ov006_OpenDeckEditRecipes` and 9 more | sure |
| `data_ov006_0225dc14` | `gOv006_PackPageDestructor` | 12 bytes that __register_global_object uses for the destructor of PackPage; other code reads the place after it (PackPagePlace) from its address | sure |
| `data_ov006_0225dc20` | `gOv006_PackPagePlace` | What stays of the pack page when it closes; used by `Ov006_InitCardList` | sure |
| `data_ov006_0225dc34` | `gOv006_PackPage` | The state of the pack page, 0x230 bytes; used by `Ov006_OpenCardListPacks` and 4 more | sure |
| `data_ov006_0225de64` | `gOv006_CardInfoDestructor` | 12 bytes that __register_global_object uses for the destructor of CardInfo | sure |
| `data_ov006_0225de70` | `gOv006_CardInfo` | The card on the upper screen, 0x38 bytes; used by `Ov006_OpenDeckEditPage` and 29 more | sure |
| `data_ov006_0225dea8` | `gOv006_PackInfoDestructor` | 12 bytes that __register_global_object uses for the destructor of PackInfo | sure |
| `data_ov006_0225deb4` | `gOv006_PackInfo` | The pack on the upper screen, 0x78 bytes; used by `Ov006_OpenCardListPacks` and 8 more | sure |
| `data_ov006_0225df2c` | `gOv006_TradeCardItems` | The items of MENU_TRADE_CARD | sure |
| `data_ov006_0225df2e` | `gOv006_FusionCardItems` | The items of MENU_FUSION_CARD | sure |
| `data_ov006_0225df30` | `gOv006_PopupDestructor` | 12 bytes that __register_global_object uses for the destructor of Popup | sure |
| `data_ov006_0225e05c` | `gOv006_DialogDestructor` | 12 bytes that __register_global_object uses for the destructor of Dialog | sure |
| `data_ov006_0225e068` | `gOv006_Dialog` | The state of the dialog, 0x8c bytes; used by `Ov006_OpenDeckEditPage` and 33 more | sure |
| `data_ov006_0225e0f4` | `gOv006_DragDestructor` | 12 bytes that __register_global_object uses for the destructor of Drag | sure |
| `data_ov006_0225e100` | `gOv006_Drag` | The card on the pen, 0x2c bytes; used by `Ov006_OpenDeckEditPage` and 19 more | sure |
| `data_ov006_0225e12c` | `gOv006_GlyphsDestructor` | 12 bytes that __register_global_object uses for the destructor of Glyphs | sure |
| `data_ov006_0225e138` | `gOv006_Glyphs` | The files of glyphs and the area to draw to, 0x50 bytes; used by `Ov006_OpenDeckEditPage` and 22 more | sure |
