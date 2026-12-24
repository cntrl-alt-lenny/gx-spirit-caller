# Readability: overlay 11 (the map of the island), EUR

Names, types, constants, comments and layout, after [`docs/source-style.md`](../source-style.md) and
the same way as [overlays 8 and 12](readability-ov008-012.md). 191 functions and 165 data symbols have
new names. The objects have the same bytes as before.
See the [file changes, guesses and original behaviour](readability-ov011-notes.md).

## What the screen is

The scene table in main (0x020c4204) has the overlay twice: as マップ (map), and as スクリプト
(script), which opens the map only to run a script. It runs on top of overlay 0.

- **The island:** the lower screen shows Duel Academy Island with five areas: Centre, West, South,
  East and North. The player chooses one and walks there.
- **An area:** larger than the screen, with the player, the buildings, the duelists and the events of
  the story. Most duelists are hidden until the player searches near them. A ring and an arrow, called
  the radar here after its file `Radar_Obj`, show how near one is.
- **The buttons** lead to walking, the PDA, the player's dorm, the duel disk and back to the island.
- **The upper screen** shows a picture of the place, the day of the week and a bar for the time of
  the day. Walking takes time.

When the player arrives, a script of overlay 0 runs, and then the map goes on or another scene
starts. A script can also let the player walk to a goal without the pen.

## Headers

- `include/game/ov011_core.h` is new: constants, types, the state of the scene (`MapWork`), the
  tables and the declarations of the overlay. `src/overlay011/ov011_core.h` is gone.
- `ov000_core.h` has five new members in `SystemWork`: `allIcons`, `showWindow`, `hideWindow`
  (0x8e8), `northOpen` (0x8f8) and `noWindow` (0x900). Nothing else in it has changed.
- `prototypes.h` has the new names and the types of the definitions.

## Functions

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov011_021c9d60` | `Ov011_ShowWindow` | Shows the window for texts, unless a script has forbidden it | sure |
| `func_ov011_021c9d80` | `Ov011_HideWindow` | Hides the window for texts, unless a script has forbidden it | sure |
| `func_ov011_021c9da0` | `Ov011_ResetWindow` | Tells the window whether it is forbidden, and sets it up again | sure |
| `func_ov011_021c9dd8` | `Ov011_IsPenLifted` | The pen was lifted in this frame | sure |
| `func_ov011_021c9e2c` | `Ov011_IsPenDown` | The pen is on the screen | sure |
| `func_ov011_021c9e80` | `Ov011_StopAmbience` | Only calls func_ov000_021b1888, which ends the sound that Ov011_PlayAmbience starts | sure |
| `func_ov011_021c9e8c` | `Ov011_PlayAmbience` | Starts an ambient sound, unless it plays already | sure |
| `func_ov011_021c9e98` | `Ov011_UpdateAmbience` | Waves, a forest or a volcano, and birds: what goes with the picture on the upper screen. On the island there is no such sound | sure |
| `func_ov011_021ca03c` | `Ov011_StartMusic` | Starts the music for the part of the day, unless a script runs or the music has to go on | sure |
| `func_ov011_021ca094` | `Ov011_GetBarY` | Where the bar of the upper screen is, with 12 fraction bits: it slides in and out | sure |
| `func_ov011_021ca0ac` | `Ov011_OnVBlank` | Set as the function for the vertical blank; loads a new highlight there | sure |
| `func_ov011_021ca0c4` | `Ov011_InitMap` | First step: clears the state, sets video memory, both engines and the 3D engine up, and puts the player on the island | sure |
| `func_ov011_021ca324` | `Ov011_LoadHitMap` | Loads the hit map of the view: a background whose colours say which area, or which spot of an area, a point belongs to | sure |
| `func_ov011_021ca3d4` | `Ov011_FreeHitMap` | Frees what Ov011_LoadHitMap loaded | sure |
| `func_ov011_021ca400` | `Ov011_GetHitMapColour` | The colour at a point, in pixels: 4 bits and the palette on the island, whose map has 32 columns, and 8 bits in an area, whose map has 64. The low 4 bits are the area or the spot, and in an area the high ones are not 0 for a building | sure |
| `func_ov011_021ca4d8` | `Ov011_GetTouchedSpot` | The area or the spot under the pen; 0: none | sure |
| `func_ov011_021ca524` | `Ov011_HideHighlight` | Hides the two highlight layers | sure |
| `func_ov011_021ca538` | `Ov011_ZoomIntoArea` | The picture of the island for a moment of the change to an area: it grows around the chosen area. value: 0 to 512 | sure |
| `func_ov011_021ca600` | `Ov011_StartHighlight` | The chosen spot starts to blink | sure |
| `func_ov011_021ca630` | `Ov011_EndHighlight` | The chosen spot blinks to its end and then no more | sure |
| `func_ov011_021ca664` | `Ov011_GetHighlightPhase` | Returns MapWork.highlightPhase | sure |
| `func_ov011_021ca67c` | `Ov011_StopHighlight` | Sets that phase to HIGHLIGHT_OFF at once | sure |
| `func_ov011_021ca694` | `Ov011_GetSpot` | The chosen spot of the area, from 1; 0: none | sure |
| `func_ov011_021ca6ac` | `Ov011_HasNewHighlight` | The picture of another area or spot is loading or fading in | sure |
| `func_ov011_021ca6c4` | `Ov011_FadeHighlight` | One frame of the highlight: that of an area fades in and stays, that of a spot blinks | sure |
| `func_ov011_021ca9e8` | `Ov011_ShowChoiceText` | Writes into the window what is chosen: the name of the place or the spot, or the description of the area | sure |
| `func_ov011_021caafc` | `Ov011_GetPlayerPicture` | Where the player is, for a command of the scripts: returns the picture for it, and in spot the colour of the place, or the spot when no place is touched | sure |
| `func_ov011_021cabbc` | `Ov011_ShowPictureAt` | Shows the chosen place or spot on the upper screen, for a part of the day or CURRENT_PART; without atOnce it fades over. The harbour has other pictures while a ship is there: which of the two it is depends on the story | sure |
| `func_ov011_021cacec` | `Ov011_ShowPicture` | Ov011_ShowPictureAt for the part of the day that it is now | sure |
| `func_ov011_021cad00` | `Ov011_FindPathToSlot` | Looks for the way to what the radar has found. The path ends beside a duelist or an event and at the entrance of a place | sure |
| `func_ov011_021cada4` | `Ov011_ChooseSpot` | Chooses the area or the spot under the pen, or with atTarget the one under the target; with MapWork.updateChoice the one that is already set. If something is new it loads the highlight, changes the picture and the sound, looks for the path there and writes the text | sure |
| `func_ov011_021cb218` | `Ov011_UpdateChoice` | One frame: chooses what was touched, if the pen was not on a button, or updates the choice when the code has changed it | sure |
| `func_ov011_021cb25c` | `Ov011_LoadHighlight` | In the vertical blank: copies a new highlight to video memory, and scrolls the layers | sure |
| `func_ov011_021cb3b4` | `Ov011_LoadBackground` | Loads the picture of the island or of the area to BG1 | sure |
| `func_ov011_021cb500` | `Ov011_ShowHelpText` | The first text in the window: what to do | sure |
| `func_ov011_021cb574` | `Ov011_StartMap` | Second step: loads the sprites, sets the buttons and the people up and opens the view. The player is on the island, or where the saved game or the last script says. For a script alone (MapWork.scriptScene) it is always the area Centre | sure |
| `func_ov011_021cbb64` | `Ov011_AddRadarSprites` | Adds the sprites of the radar (Radar_Obj) | sure |
| `func_ov011_021cbc08` | `Ov011_SetTarget` | Stores the point that the radar and the screen work with | sure |
| `func_ov011_021cbc1c` | `Ov011_UpdateRadar` | Finds what is nearest to the target and sets the signal. A duelist appears after SEARCH_FRAMES frames with the target close by | sure |
| `func_ov011_021cbf28` | `Ov011_DrawRadar` | Draws the ring and, with a signal, the arrow. The arrow swings to its angle like a needle | sure |
| `func_ov011_021cc140` | `Ov011_RestartPersonAnimation` | Starts an animation of the figures from its first frame | sure |
| `func_ov011_021cc15c` | `Ov011_IsPersonAnimationOver` | The animation shows its last frame | sure |
| `func_ov011_021cc194` | `Ov011_AddPersonSprites` | Adds the sprites of a figure (HitoObj) | sure |
| `func_ov011_021cc250` | `Ov011_AnimatePeople` | One frame of the animations that all duelists and shadows share | sure |
| `func_ov011_021cc27c` | `Ov011_AddEventSprites` | The same as Ov011_AddPersonSprites for the sign of an event. Ov011_AnimateEvents runs its only animation | sure |
| `func_ov011_021cc344` | `Ov011_AnimateEvents` | One frame of the sign that all events share | sure |
| `func_ov011_021cc374` | `Ov011_GetTouchedButton` | The button that is pressed or chosen, or 0 | sure |
| `func_ov011_021cc3d4` | `Ov011_ResetButtons` | No button is chosen any more | sure |
| `func_ov011_021cc424` | `Ov011_AddButtonSprites` | Adds the sprites of a button (SitaMapButton) | sure |
| `func_ov011_021cc4c8` | `Ov011_DrawButton` | A pressed button has another frame, and a chosen one a frame around it that blinks | sure |
| `func_ov011_021cc5c4` | `Ov011_AddBarSprites` | Adds the sprites of the time bar on the upper screen | sure |
| `func_ov011_021cc664` | `Ov011_DrawTimeBar` | Fills the bar from one time to another, in pieces of 8 pixels and one shorter piece, and puts a mark at each of its two ends | sure |
| `func_ov011_021cc7a0` | `Ov011_GetWalkingTime` | How much of the day a way takes. A day has 255 parts: 2048 pixels in an area, 3 * 1024 on the island | sure |
| `func_ov011_021cc7dc` | `Ov011_GetPathTime` | Ov011_GetWalkingTime for the length of the path | sure |
| `func_ov011_021cc7f8` | `Ov011_SpendPathTime` | Moves the time on by what the path takes, if there is one | sure |
| `func_ov011_021cc814` | `Ov011_UpdateTimeBar` | Shows the time now and at the end of the path; while the player walks, the start moves on | sure |
| `func_ov011_021cc8bc` | `Ov011_DrawWeekday` | Draws the sprite of Youbi_# (day of the week) for func_020190c0 | sure |
| `Bg_SetScroll` | `Ov011_ScrollBackgrounds` | Scrolls the picture, and in an area the highlight with it | sure |
| `func_ov011_021cc9b4` | `Ov011_KeepIslandScroll` | Keeps the scrolling of the island when an area opens, and takes it back later | sure |
| `func_ov011_021cca04` | `Ov011_LimitScroll` | Keeps the screen inside the picture, and out of the closed part of the North | sure |
| `func_ov011_021ccad8` | `Ov011_SnapTargetToSlot` | Moves the target to the middle of what the radar has found; returns 1 if it was not there | sure |
| `func_ov011_021ccb6c` | `Ov011_UpdateScroll` | One frame. The pen sets the target; when it is lifted the screen moves to the target or to what the radar has found. After that, and on a walk, the screen slides there by itself | sure |
| `func_ov011_021ccf3c` | `Ov011_ScrollToTarget` | Lets the screen slide to the target | sure |
| `func_ov011_021ccf8c` | `Ov011_CentreOnTarget` | Puts the target into the middle of the screen at once | sure |
| `func_ov011_021ccfcc` | `Ov011_ScrollToPlayer` | Lets the screen slide to the player, and stay there | sure |
| `func_ov011_021cd024` | `Ov011_CentreOnPlayer` | Puts the player into the middle of the screen, without a look at the edges of the picture | sure |
| `func_ov011_021cd048` | `Ov011_LoadPlaceSprites` | Loads the buildings of an area in place of the last ones | sure |
| `func_ov011_021cd0dc` | `Ov011_AddPlaceSprites` | The same as Ov011_AddPersonSprites for the buildings of the area | sure |
| `func_ov011_021cd190` | `Ov011_FindOpenPlaces` | Finds out which places of the area are open: a bit for each | sure |
| `func_ov011_021cd1fc` | `Ov011_FindPlaceByColour` | The index in the area of the place that has this colour in the hit map, or -1 | sure |
| `func_ov011_021cd268` | `Ov011_FindPlaceByNumber` | The index in the area of the place that has this number in main, or -1 | sure |
| `func_ov011_021cd2d4` | `Ov011_GetPlaceTarget` | Gives the middle of a place, and returns its colour in the hit map; 0: it is not in the area | sure |
| `func_ov011_021cd35c` | `Ov011_DrawPlaces` | Draws the open places, one of them with its outline: that under the pen, or under the target while a direction key is held. It is the touched place then | sure |
| `func_ov011_021cd574` | `Ov011_DrawShips` | Two ships in the harbour of the West, by the story | likely |
| `func_ov011_021cd638` | `Ov011_UpdatePlaces` | In an area: Ov011_DrawPlaces and Ov011_DrawShips | sure |
| `func_ov011_021cd65c` | `Ov011_PrepareWalkGrid` | Loads the walk map of the area and says which colours of it are blocked | sure |
| `func_ov011_021cd6d0` | `Ov011_GetPathLength` | Returns MapWork.pathLength | sure |
| `func_ov011_021cd6e0` | `Ov011_GetAreaDistance` | Reads gOv011_AreaDistances | sure |
| `func_ov011_021cd700` | `Ov011_MeasurePath` | The length of the way: from the table on the island, from the curve in an area | sure |
| `func_ov011_021cd754` | `Ov011_FindPathToArea` | Puts the path to another area together from the sections of its route. A section with a negative number is walked backwards. The first point of every section but the first is left out, as the section before ends there | sure |
| `func_ov011_021cd940` | `Ov011_FindPathToPoint` | Looks for a path to a point of the area, and makes a curve through the middle of its tiles. There may be none | sure |
| `func_ov011_021cdb7c` | `Ov011_HasPath` | Returns MapWork.hasPath | sure |
| `func_ov011_021cdb94` | `Ov011_ClearPath` | Clears MapWork.hasPath | sure |
| `func_ov011_021cdbac` | `Ov011_RemovePerson` | The slot is no longer present, found or in a place | sure |
| `func_ov011_021cdbd8` | `Ov011_GetDuelistInPlace` | The duelist inside a place whom the player has not met there yet; 0: none | sure |
| `func_ov011_021cdc3c` | `Ov011_SetDuelistMet` | Sets a bit in the record of the duelist. The scene sets it after a talk; Ov011_GetDuelistInPlace leaves such a duelist out | likely |
| `func_ov011_021cdc68` | `Ov011_PlacePeople` | The duelists of the area get random free tiles, those inside a place the point of its picture, and the events their own points. On the island there is nobody but the player | sure |
| `func_ov011_021ce190` | `Ov011_ChangeView` | Shows the island or the chosen area: picture, hit map, buildings, window, people and music. keepPlayer: the player has a position already. keepPlace: so has the touched place | sure |
| `func_ov011_021ce324` | `Ov011_OpenView` | Ov011_ChangeView with a new position for the player | sure |
| `func_ov011_021ce334` | `Ov011_OpenViewWithPlayer` | The same; the player can keep the position | sure |
| `func_ov011_021ce344` | `Ov011_GoToArea` | The player goes to the chosen area; if it is there already the view changes at once | sure |
| `func_ov011_021ce3a4` | `Ov011_ConfirmChoice` | Goes to the chosen area, or to what the radar has found; returns 0 if there is nothing yet | sure |
| `func_ov011_021ce4d4` | `Ov011_LeaveArea` | Starts STEP_LEAVE_AREA | sure |
| `func_ov011_021ce50c` | `Ov011_ReadInput` | The keys choose an area on the island and move the target in an area; A leads to the buttons, and B back. Then come a double touch and the buttons themselves | sure |
| `func_ov011_021ceebc` | `Ov011_PlacePlayer` | Puts the player on the entrance of the chosen area, or on the island on the area where the player is; the target too | sure |
| `func_ov011_021cef38` | `Ov011_EnterAreaAt` | Opens an area with the player at a point of it, in pixels | sure |
| `func_ov011_021cefb4` | `Ov011_PutPlayerAtRedDorm` | Puts the player at the first place of the West, which is the Red Dorm | sure |
| `func_ov011_021ceffc` | `Ov011_StartWalking` | Sets MapWork.walking; on the island the player belongs to the new area at once | sure |
| `func_ov011_021cf048` | `Ov011_EndWalking` | Clears MapWork.walking | sure |
| `func_ov011_021cf060` | `Ov011_HasArrived` | The player is at the end of the path, or there is none | sure |
| `func_ov011_021cf0a4` | `Ov011_IsNotWalking` | MapWork.walking is not WALK_NOW | sure |
| `func_ov011_021cf0c8` | `Ov011_MovePlayer` | One frame: moves the player on along the path | sure |
| `func_ov011_021cf1f8` | `Ov011_SetButtonShown` | Shows or hides one of the five buttons | sure |
| `func_ov011_021cf228` | `Ov011_UpdateButtons` | Runs and draws the buttons. BUTTON_BACK is only there in an area | sure |
| `func_ov011_021cf2b8` | `Ov011_StartScript` | Sets the first step of Ov011_UpdateScript | sure |
| `func_ov011_021cf2dc` | `Ov011_IsScriptOver` | No step of Ov011_UpdateScript is left | sure |
| `func_ov011_021cf2fc` | `Ov011_SetDuel` | Who the next duel is against, and where | likely |
| `func_ov011_021cf358` | `Ov011_RunStoryScript` | Runs the script that main has chosen; returns the field for a duel at the spot of the player | sure |
| `func_ov011_021cf3a4` | `Ov011_IsPlaceWithScene` | The Duel Academy and the Red Dorm have scenes of their own | sure |
| `func_ov011_021cf3dc` | `Ov011_MeetPerson` | The player has arrived at what the radar had found. In a place: runs the script of the duelist who is there or of the story, starts the scene of the place, or says that nobody is here. Outside: the script of the duelist or the event | sure |
| `func_ov011_021cf640` | `Ov011_UpdateScript` | One frame of the script, if there is one | sure |
| `func_ov011_021cfa50` | `Ov011_CancelWalk` | Back to the choice, after a menu that was closed | sure |
| `func_ov011_021cfaf8` | `Ov011_SetPhase` | Sets the phase and STEP_READY | sure |
| `func_ov011_021cfb24` | `Ov011_LeaveMap` | Fades the map out after a moment | sure |
| `func_ov011_021cfb70` | `Ov011_FinishViewChange` | Goes on with the phase after a change of the view | sure |
| `func_ov011_021cfbcc` | `Ov011_UpdateViewChange` | One frame of the steps 1 to 5. The picture of the island grows around the area while the screen turns white, and then the area appears out of the white; back it is the other way round | sure |
| `func_ov011_021cff48` | `Ov011_GetGoal` | Where the goal duelist is: the duelist's own number, or the number of the place | sure |
| `func_ov011_021cff9c` | `Ov011_StartStory` | Runs a script before the player can choose | sure |
| `func_ov011_021cffe4` | `Ov011_UpdateArrival` | One frame of PHASE_ARRIVAL; returns 1 when the scene ends | sure |
| `func_ov011_021d02a4` | `Ov011_UpdateChoosing` | One frame of PHASE_CHOOSING; returns 1 when the scene ends | sure |
| `func_ov011_021d07b0` | `Ov011_UpdateMap` | Third step, once a frame until the scene ends | sure |
| `func_ov011_021d0884` | `Ov011_FreeMap` | Frees most of what Ov011_StartMap loaded | sure |
| `func_ov011_021d091c` | `Ov011_GoToRoom` | Sets the result that leads to the scene ROOM | sure |
| `func_ov011_021d0938` | `Ov011_FinishMap` | Last step: keeps the position of the player and tells main what comes next. The way home to the room takes time, too | sure |
| `func_ov011_021d0afc` | `Ov011_RunMapScene` | Runs one step of the scene; returns 1 after the last one. The table of scenes points here | sure |
| `func_ov011_021d0b4c` | `Ov011_RunScriptScene` | The same steps for the scene that is only there for a script | sure |
| `func_ov011_021d0bb0` | `Ov011_InitPerson` | Clears a slot and sets its two drawing functions | sure |
| `func_ov011_021d0c1c` | `Ov011_ClearPeople` | Clears gOv011_People | sure |
| `func_ov011_021d0c38` | `Ov011_AddPerson` | Takes a free slot; returns -1 if there is none | sure |
| `func_ov011_021d0cac` | `Ov011_FindNearestSlot` | What is nearest to a point: a duelist outside, an event or a place. Sets the slot, and returns the distance with 12 fraction bits | sure |
| `func_ov011_021d0e58` | `Ov011_SetPersonAnimation` | Writes MapPerson.figure, the animation | sure |
| `func_ov011_021d0e88` | `Ov011_FindDuelist` | The slot of a duelist, or -1 | sure |
| `func_ov011_021d0ed0` | `Ov011_SetPersonDuelist` | Writes MapPerson.duelist | sure |
| `func_ov011_021d0f18` | `Ov011_GetPersonDuelist` | Reads MapPerson.duelist | sure |
| `func_ov011_021d0f38` | `Ov011_SetPersonEvent` | Writes MapPerson.event | sure |
| `func_ov011_021d0f6c` | `Ov011_GetPersonEvent` | Reads MapPerson.event | sure |
| `func_ov011_021d0f8c` | `Ov011_SetPersonIcon` | Stores where the picture and the palette of the icon are | sure |
| `func_ov011_021d0fb0` | `Ov011_SetPersonPosition` | Writes MapPerson.x and y | sure |
| `func_ov011_021d0fd4` | `Ov011_SetPersonKind` | Writes MapPerson.kind | sure |
| `func_ov011_021d0ffc` | `Ov011_GetSlotKind` | SLOT_; slots from PLACE_SLOT on are always places | sure |
| `func_ov011_021d1028` | `Ov011_GetSlotPlace` | The PLACE_ of a slot that stands for a place | sure |
| `func_ov011_021d1058` | `Ov011_SetPersonPlace` | Writes MapPerson.place | sure |
| `func_ov011_021d1080` | `Ov011_GetSlotPosition` | Where a person is, or the centre of a place | sure |
| `func_ov011_021d1110` | `Ov011_GetSlotEntrance` | Where the player goes to: the entrance of a place, or the person | sure |
| `func_ov011_021d11a0` | `Ov011_SetPersonPresent` | Writes MapPerson.present | sure |
| `func_ov011_021d11c8` | `Ov011_SetPersonShown` | Writes MapPerson.shown | sure |
| `func_ov011_021d11f0` | `Ov011_IsPersonPresent` | Reads MapPerson.present | sure |
| `func_ov011_021d1210` | `Ov011_IsPersonUsed` | Reads MapPerson.used | sure |
| `func_ov011_021d1230` | `Ov011_SetPersonFound` | Shows a person that was hidden, a duelist with a flash; or hides one | sure |
| `func_ov011_021d129c` | `Ov011_IsPersonFound` | Reads MapPerson.found | sure |
| `func_ov011_021d12c0` | `Ov011_SortPeople` | Puts the people into the order of their y, by Shell sort: who stands further down is in front | sure |
| `func_ov011_021d1434` | `Ov011_LoadPersonIcon` | Loads the picture of the face of a duelist into the memory for sprites; or with onlyPalette the palette, which all faces share | sure |
| `func_ov011_021d1514` | `Ov011_DrawPerson` | Draws a figure with its shadow, or the sign of an event; and over the head of a duelist whom the player knows the icon of the face. A duelist inside a place has only the icon | sure |
| `func_ov011_021d1884` | `Ov011_DrawPeople` | Calls Ov011_DrawPerson for all ten slots | sure |
| `func_ov011_021d18b4` | `Ov011_GetPlaceCentre` | The middle of a place, from the table of the areas | sure |
| `func_ov011_021d191c` | `Ov011_WalkToGoal` | Starts the walk inside the area. Only Ov011_UpdateRadar finds the slot that belongs to it | sure |
| `func_ov011_021d1b48` | `Ov011_IsStillWalking` | Ends the walk when the player has arrived, and returns 0 then | sure |
| `func_ov011_021d1b70` | `Ov011_GoToGoal` | Starts the way to a goal; Ov011_UpdateGoal goes on with it | sure |
| `func_ov011_021d1c80` | `Ov011_GoToGoalArea` | Chooses the area of the goal and starts to walk there | sure |
| `func_ov011_021d1ce8` | `Ov011_LeaveAreaForGoal` | Leaves the area as a step on the way to a goal | sure |
| `func_ov011_021d1d18` | `Ov011_GetGoalStep` | GOAL_; 0: no goal, or it is reached | sure |
| `func_ov011_021d1d30` | `Ov011_UpdateGoal` | One frame of the way to a goal, by GOAL_ | sure |
| `func_ov011_021d1f04` | `Ov011_AddPartOfDay` | Most fields come in three: for the day, the evening and the night. Adds the part of the day to these | likely |
| `func_ov011_021d1f9c` | `Ov011_GetSpotField` | Reads gOv011_SpotFields and adds the part of the day | likely |
| `func_ov011_021d1fc8` | `Ov011_GetPlaceField` | The same with gOv011_PlaceFields, by the number that a place has in main | likely |
| `func_ov011_021d2008` | `Ov011_InitGrid` | Frees and clears the list twice, as the original does | sure |
| `func_ov011_021d20e8` | `Ov011_IsTileBlocked` | The player cannot walk on this tile | sure |
| `func_ov011_021d2118` | `Ov011_GetGridSize` | Returns the width and height of the grid | sure |
| `func_ov011_021d2138` | `Ov011_SetBlockedColours` | Stores which colours of the walk map are blocked, a bit for each | sure |
| `func_ov011_021d2158` | `Ov011_AddGridTiles` | Reads the tiles out of the map of a background file: the number of each tile is its colour | sure |
| `func_ov011_021d2278` | `Ov011_GetSearch` | The state of a search that has not found a path yet; 0: it has. The goal is not used | likely |
| `func_ov011_021d2290` | `Ov011_GetTile` | The tile of a point | sure |
| `func_ov011_021d22d4` | `Ov011_GetDistance` | The distance of two points | sure |
| `func_ov011_021d2330` | `Ov011_GetTileDistance` | The distance in tiles, with 12 fraction bits | sure |
| `func_ov011_021d2390` | `Ov011_GetStepCost` | What a step to a tile from the one before costs: less if it gets closer to the goal | likely |
| `func_ov011_021d2428` | `Ov011_GetFreeNeighbours` | Makes the list of the tiles around one that are not blocked | sure |
| `func_ov011_021d2c5c` | `Ov011_IsSearchStopped` | Not 0 would stop the search; here it always goes on to the end | likely: it only returns 0 |
| `func_ov011_021d2c64` | `Ov011_CreatePathFinder` | Allocates the state of the path search of overlay 0 | sure |
| `func_ov011_021d2c8c` | `Ov011_SetPathStart` | Stores the start of the search | sure |
| `func_ov011_021d2c94` | `Ov011_GetPathStart` | Returns the start of the search | sure |
| `func_ov011_021d2ca8` | `Ov011_SetPathGoal` | Sets the goal, and forgets the last path | sure |
| `func_ov011_021d2d04` | `Ov011_GetPathGoal` | Returns the goal | sure |
| `func_ov011_021d2d18` | `Ov011_IsPathFound` | Returns the bit that the search sets | sure |
| `func_ov011_021d2d28` | `Ov011_FindPath` | Runs the search in overlay 0 | sure |
| `func_ov011_021d2d3c` | `Ov011_GetPathTileCount` | The number of tiles of the path | sure |
| `func_ov011_021d2d44` | `Ov011_GetPathTile` | Gives a tile of the path, not a point | sure |
| `func_ov011_021d2d6c` | `Ov011_LoadWalkGrid` | Sets the size of gOv011_WalkGrid and reads its tiles from a file | sure |
| `func_ov011_021d2da0` | `Ov011_SetWalkGridColours` | Ov011_SetBlockedColours for gOv011_WalkGrid | sure |
| `func_ov011_021d2db8` | `Ov011_FreeWalkGrid` | Frees its tiles | sure |
| `func_ov011_021d2de4` | `Ov011_GetRandomFreeTile` | A tile that is free, as are the four next to it, and that is not at the edge | sure |
| `func_ov011_021d2f50` | `Ov011_DestructGrid` | The destructor of the grid | sure |

## Data

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov011_021d2fb4` | `gOv011_ButtonLooks` | The two frames of each animation: free and pressed | sure |
| `data_ov011_021d2fbe` | `gOv011_ZoomCentres` | The point around which the picture of the island grows, for each area | sure |
| `data_ov011_021d2fc8` | `gOv011_AreaWidths` | {width, height} in tiles, for the island and the areas | sure |
| `data_ov011_021d2fc9` | `gOv011_AreaHeights` | The same table from its second byte on | sure |
| `data_ov011_021d2fd4` | `gOv011_WeekdayFiles` | The four files of Youbi_# | sure |
| `data_ov011_021d2fe4` | `gOv011_ButtonPositions` | Where the five buttons are | sure |
| `data_ov011_021d2ff8` | `gOv011_ButtonSizes` | How large they are | sure |
| `data_ov011_021d300c` | `gOv011_AreaEntrances` | Where the player stands in an area after coming from the island | sure |
| `data_ov011_021d3020` | `gOv011_NextAreas` | The area that each direction key leads to | sure |
| `data_ov011_021d3034` | `gOv011_IslandPositions` | Where each area is on the island | sure |
| `data_ov011_021d305f` | `gOv011_PlacePicturesFrom1` | One byte before that table: the code takes the low 4 bits of the colour of a place for a number from 1 | sure |
| `data_ov011_021d3060` | `gOv011_PlacePictures` | The picture of each place for the upper screen. Three tables behind it that the overlay does not use are in the same object | sure for the pictures; the points behind them are a guess |
| `data_ov011_021d30f8` | `gOv011_MapFiles` | The sprites that every area needs: figures, buttons, radar, and the sign of an event | sure |
| `data_ov011_021d3138` | `gOv011_PlaceFiles` | The sprites of the buildings of the areas | sure |
| `data_ov011_021d3177` | `gOv011_SpotPicturesFrom1` | A place in memory that the code does not mean, see [Files](readability-ov011-notes.md#files) | sure |
| `data_ov011_021d3178` | `gOv011_NorthFiles` | Its last row | sure |
| `data_ov011_021d3188` | `gOv011_SpotPictures` | The picture for each spot of an area on the upper screen, PICTURE_ | sure |
| `data_ov011_021d31d8` | `gOv011_AreaDistances` | The length of the way between two areas | sure |
| `data_ov011_021d323c` | `gOv011_AreaRoutes` | Which sections of path lead from one area to another | sure |
| `data_ov011_021d32ba` | `gOv011_RouteSections` | The points of these sections | sure |
| `data_ov011_021d32d8` | `gOv011_AreasFrom1` | gOv011_Areas, counted from AREA_CENTRE = 1 | sure |
| `data_ov011_021d32d9` | `gOv011_AreaPlaces` | The places in it | sure |
| `data_ov011_021d334a` | `gOv011_Areas` | For each area: its places, their positions, centres, colours and entrances | sure |
| `data_ov011_021d3374` | `gOv011_PlaceX` | The centres in gOv011_Areas | sure |
| `data_ov011_021d3376` | `gOv011_PlaceY` | Their second half | sure |
| `data_ov011_021d3394` | `gOv011_PlaceColours` | The colours in gOv011_Areas | sure |
| `data_ov011_021d33bc` | `gOv011_WestArea` | The second entry of gOv011_Areas | sure |
| `data_ov011_021d3583` | `gOv011_SpotTexts` | Where the names of the spots of each area start in the text | sure |
| `data_ov011_021d358b` | `gOv011_PlaceTexts` | The same for the names of the places | sure |
| `data_ov011_021d3594` | `gOv011_GoalPoints` | Four points that a script can name as a goal | sure |
| `data_ov011_021d35ac` | `gOv011_PlaceList` | All places in the order of PLACE_ | sure |
| `data_ov011_021d35c8` | `gOv011_FirstPlaces` | The first place of each area | sure |
| `data_ov011_021d35d0` | `gOv011_PlaceFields` | The field for each place, by its number in main | likely |
| `data_ov011_021d35ec` | `gOv011_SpotFields` | The field for each spot, used by Ov011_GetSpotField | likely |
| `data_ov011_021d38a8` | `gOv011_AreaPaths` | The island with one area lighter | sure |
| `data_ov011_021d38bc` | `gOv011_MapSteps` | The four steps of the scene: init, start, update, finish | sure |
| `data_ov011_021d38d0` | `gOv011_BackgroundPaths` | The pictures of the island and of the areas | sure |
| `data_ov011_021d38e8` | `gOv011_HitMapPaths` | The hit maps of the island and of the areas; the table goes on in the next one | sure |
| `data_ov011_021d38f0` | `gOv011_SpotPathsFrom1` | The rest of it. The code also counts the pictures of the spots from here | sure |
| `data_ov011_021d3900` | `gOv011_WalkMapPaths` | The walk map of each area, and the areas with one spot lighter | sure |
| `data_ov011_021d403c` | `gOv011_Map` | MapWork, the state of the scene | sure |
| `data_ov011_021d40ac` | `gOv011_Allocator` | MapWork.allocator | sure |
| `data_ov011_021d40bc` | `gOv011_WeekdayAnimations` | MapWork.weekdayAnimations | sure |
| `data_ov011_021d40c0` | `gOv011_WeekdayCells` | MapWork.weekdayCells | sure |
| `data_ov011_021d40c4` | `gOv011_WeekdaySprites` | MapWork.weekdaySprites | sure |
| `data_ov011_021d40e0` | `gOv011_WeekdayLoaded` | MapWork.weekdayLoaded | sure |
| `data_ov011_021d40e8` | `gOv011_PersonAnimations` | MapWork.personAnimations | sure |
| `data_ov011_021d40ec` | `gOv011_ButtonAnimations` | MapWork.buttonAnimations | sure |
| `data_ov011_021d40f0` | `gOv011_RadarAnimations` | MapWork.radarAnimations | sure |
| `data_ov011_021d40f4` | `gOv011_EventAnimations` | MapWork.eventAnimations | sure |
| `data_ov011_021d40fc` | `gOv011_PersonCells` | MapWork.personCells | sure |
| `data_ov011_021d4100` | `gOv011_ButtonCells` | MapWork.buttonCells | sure |
| `data_ov011_021d4104` | `gOv011_RadarCells` | MapWork.radarCells | sure |
| `data_ov011_021d4108` | `gOv011_EventCells` | MapWork.eventCells | sure |
| `data_ov011_021d4110` | `gOv011_PersonSprites` | MapWork.personSprites | sure |
| `data_ov011_021d4120` | `gOv011_ButtonSprites` | MapWork.buttonSprites | sure |
| `data_ov011_021d4140` | `gOv011_RadarSprites` | MapWork.radarSprites | sure |
| `data_ov011_021d4154` | `gOv011_PlaceSprites` | MapWork.placeSprites | sure |
| `data_ov011_021d4174` | `gOv011_EventSprites` | MapWork.eventSprites | sure |
| `data_ov011_021d4178` | `gOv011_PersonLoaded` | MapWork.personLoaded | sure |
| `data_ov011_021d4180` | `gOv011_ButtonLoaded` | MapWork.buttonLoaded | sure |
| `data_ov011_021d4188` | `gOv011_RadarLoaded` | MapWork.radarLoaded | sure |
| `data_ov011_021d4190` | `gOv011_EventLoaded` | MapWork.eventLoaded | sure |
| `data_ov011_021d41a0` | `gOv011_Buttons` | MapWork.buttons | sure |
| `data_ov011_021d4218` | `gOv011_Script` | MapWork.script | sure |
| `data_ov011_021d426c` | `gOv011_Target` | MapWork.targetX and targetY | sure |
| `data_ov011_021d4660` | `gOv011_People` | The ten people of an area | sure |
| `data_ov011_021d4664` | `gOv011_PeopleY` | MapPerson.y of the first one | sure |
| `data_ov011_021d4670` | `gOv011_PeopleIconTiles` | MapPerson.iconTiles of the first one | sure |
| `data_ov011_021d4674` | `gOv011_PeopleIconPalettes` | MapPerson.iconPalette of the first one | sure |
| `data_ov011_021d480c` | `gOv011_WalkGrid` | What the ground of the area is like, 32 x 32 tiles | sure |

## Paths

| Address | Name from file |
|---|---|
| `021d3660` | `PathEmpty` |
| `021d3664` | `PathHMori` |
| `021d3678` | `PathKMori` |
| `021d368c` | `PathKYama` |
| `021d36a0` | `PathHMiti` |
| `021d36b4` | `PathNGake` |
| `021d36c8` | `PathMKohan` |
| `021d36dc` | `PathTMori2` |
| `021d36f0` | `PathTMichi` |
| `021d3704` | `PathNMichi` |
| `021d3718` | `PathNMori2` |
| `021d372c` | `PathMKawa2` |
| `021d3740` | `PathMMichi` |
| `021d3754` | `PathMMori3` |
| `021d3768` | `PathNMori1` |
| `021d377c` | `PathMKawa1` |
| `021d3790` | `PathMMori1` |
| `021d37a4` | `PathTMori1` |
| `021d37b8` | `PathMMori2` |
| `021d37cc` | `PathHKaigan` |
| `021d37e0` | `PathNMinato` |
| `021d37f4` | `PathYoubiNanr` |
| `021d3808` | `PathYoubiNcer` |
| `021d381c` | `PathYoubiNcgr` |
| `021d3830` | `PathYoubiNclr` |
| `021d3844` | `PathHitoObjNcer` |
| `021d3858` | `PathHitoObjNanr` |
| `021d386c` | `PathHitoObjNcgr` |
| `021d3880` | `PathHitoObjNclr` |
| `021d3894` | `PathKKaigan` |
| `021d39e0` | `PathMKaigan3` |
| `021d39f4` | `PathEventKunNclr` |
| `021d3a08` | `PathSimaKita` |
| `021d3a1c` | `PathEventKunNcgr` |
| `021d3a30` | `PathNKaigan1` |
| `021d3a44` | `PathEventKunNcer` |
| `021d3a58` | `PathKitaObjNcgr` |
| `021d3a6c` | `PathTAcademy` |
| `021d3a80` | `PathKitaObjNclr` |
| `021d3a94` | `PathNKaigan2` |
| `021d3aa8` | `PathNisiObjNclr` |
| `021d3abc` | `PathNisiObjNcgr` |
| `021d3ad0` | `PathKitaMap` |
| `021d3ae4` | `PathMKaigan2` |
| `021d3af8` | `PathMKaigan1` |
| `021d3b0c` | `PathEventKunNanr` |
| `021d3b20` | `PathKitaObjNanr` |
| `021d3b34` | `PathNisiObjNanr` |
| `021d3b48` | `PathNisiObjNcer` |
| `021d3b5c` | `PathKitaObjNcer` |
| `021d3b70` | `PathNisiMap` |
| `021d3b84` | `PathSimaNisi` |
| `021d3b98` | `PathRadarObjNclr` |
| `021d3bb0` | `PathSimaTyuou` |
| `021d3bc8` | `PathNisiAtari` |
| `021d3be0` | `PathRadarObjNcgr` |
| `021d3bf8` | `PathHSunahama` |
| `021d3c10` | `PathTyuouMap` |
| `021d3c28` | `PathRadarObjNcer` |
| `021d3c40` | `PathKitaAtari` |
| `021d3c58` | `PathRadarObjNanr` |
| `021d3c70` | `PathMinamiMap` |
| `021d3c88` | `PathMinamiObjNcer` |
| `021d3ca0` | `PathMinamiObjNanr` |
| `021d3cb8` | `PathAreaAtari` |
| `021d3cd0` | `PathMinamiObjNcgr` |
| `021d3ce8` | `PathHigasiObjNcer` |
| `021d3d00` | `PathHigasiObjNanr` |
| `021d3d18` | `PathHigasiObjNcgr` |
| `021d3d30` | `PathHigasiObjNclr` |
| `021d3d48` | `PathHigasiMap` |
| `021d3d60` | `PathSimaMinami` |
| `021d3d78` | `PathSimaHigasi` |
| `021d3d90` | `PathTyuouAtari` |
| `021d3da8` | `PathMinamiObjNclr` |
| `021d3dc0` | `PathMapSita01` |
| `021d3dd8` | `PathMinamiAtari` |
| `021d3df0` | `PathHigasiAtari` |
| `021d3e08` | `PathSatelliteNsbma` |
| `021d3e20` | `PathTyuouObj1Ncer` |
| `021d3e38` | `PathSatelliteNsbmd` |
| `021d3e50` | `PathTyuouObj1Nanr` |
| `021d3e68` | `PathTyuouObj1Ncgr` |
| `021d3e80` | `PathTyuouObj1Nclr` |
| `021d3e98` | `PathSatelliteNsbca` |
| `021d3eb0` | `PathSitaMapButtonNcer` |
| `021d3ecc` | `PathSitaMapButtonNanr` |
| `021d3ee8` | `PathSitaMapButtonNcgr` |
| `021d3f04` | `PathSitaMapButtonNclr` |
| `021d3f3c` | `PathTyuouArukiAtari` |
| `021d3f58` | `PathNisiArukiAtari2` |
| `021d3f74` | `PathMinamiArukiAtari` |
| `021d3f90` | `PathHigasiArukiAtari` |
| `021d3fac` | `PathNoPerson` |

The variables that start at zero stay in three assembly files in `src/overlay011/bss`.
