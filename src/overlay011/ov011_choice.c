#include "game/ov011_core.h"

/* Looks for the way to what the radar has found. The path ends beside a duelist or an event and at
 * the entrance of a place. */
void Ov011_FindPathToSlot(int slot) {
    MapWork *map = &gOv011_Map;
    int point[2];

    if (gOv011_MapScene.work.signal == SIGNAL_FOUND) {
        Ov011_GetSlotEntrance(slot, &point[0], &point[1]);
        if (Ov011_GetSlotKind(slot) == SLOT_DUELIST || Ov011_GetSlotKind(slot) == SLOT_EVENT) {
            point[0] += FX(16);
        }
        Ov011_EndWalking();
        Ov011_FindPathToPoint(point);
        map->pathSlot = slot;
        return;
    }
    Ov011_ClearPath();
}

/* Chooses the area or the spot under the pen, or with atTarget the one under the target; with
 * MapWork.updateChoice the one that is already set. If something is new it loads the highlight,
 * changes the picture and the sound, looks for the path there and writes the text. */
void Ov011_ChooseSpot(int atTarget) {
    int x, y;
    u32 flags;
    MapWork *map = &gOv011_Map;
    int spot = 0;

    Touch_GetPoint(&x, &y);
    flags = gOv011_MapScene.work.updateChoice;
    x += gOv011_MapScene.work.scroll.x >> 12;
    y += gOv011_MapScene.work.scroll.y >> 12;
    if (flags) {
        switch (map->view) {
        case VIEW_ISLAND:
            spot = map->area;
            break;
        case VIEW_AREA:
            spot = map->spot;
            break;
        }
    } else if (atTarget) {
        x = map->target.x >> 12;
        y = map->target.y >> 12;
        spot = Ov011_GetHitMapColour(x, y) & 0xf;
        switch (map->view) {
        case VIEW_ISLAND:
            map->area = spot;
            break;
        case VIEW_AREA:
            map->spot = spot;
            break;
        }
    } else if (Ov011_GetGoalStep() == GOAL_NONE && Ov011_IsMapScriptIdle() != 0
            && !map->storyFollows) {
        spot = Ov011_GetHitMapColour(x, y) & 0xf;
        if (spot) {
            switch (map->view) {
            case VIEW_ISLAND:
                map->area = spot;
                break;
            case VIEW_AREA:
                map->spot = spot;
                break;
            }
        }
    }
    map->updateChoice = 0;
    if (!spot) {
        return;
    }
    if (map->newHighlight) {
        return;
    }
    if (spot == map->highlight && map->shownPlace == map->touchedPlace
            && map->signal == map->shownSignal && map->shownSlot == map->targetSlot) {
        return;
    }
    if (map->highlight != spot) {
        map->highlight = spot;
        map->newHighlight = 1;
        Ov000_RemoveBlendPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP, PLANES_AND_BACKDROP);
        Ov000_AddBlendPlanes(SCREEN_MAIN, HIGHLIGHT_PLANES, PLANE_BG1);
        Ov000_SetBlendWeights(SCREEN_MAIN, 0, 16);
        Ov000_UpdateScreens();
        Ov000_HidePlanes(SCREEN_MAIN, HIGHLIGHT_PLANES);
        map->fade = 0;
        if (!atTarget && map->view == VIEW_ISLAND && Ov000_IsScriptDone() != 0
                && !map->goalStarted) {
            PLAY_SOUND(SOUND_CURSOR);
        }
    }
    if (spot) {
        switch (map->view) {
        case VIEW_ISLAND:
            /* 0x4000: 256 x 256 pixels, for this kind of layer. */
            REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(24) | 0x4000;
            map->highlightFile = File_Load(gOv011_AreaPaths[spot - 1], 4, 0);
            REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 2;
            break;
        case VIEW_AREA:
            REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(24) | BG_SLOT_PLUS_2
                | BG_WIDTH_512 | BG_HEIGHT_512;
            map->highlightFile = File_Load(SPOT_PATH(map->area, spot), 4, 0);
            break;
        }
        if (map->helpShown) {
            map->helpShown = 0;
            Ov000_ClearName();
        }
        switch (map->view) {
        case VIEW_AREA:
            Ov011_ShowPicture(0);
            Ov011_UpdateAmbience(VIEW_AREA);
            Ov011_FindPathToSlot(map->targetSlot);
            break;
        case VIEW_ISLAND:
            Ov000_ChangeBackground(0, PICTURE_ISLAND, SysWork_GetPartOfDay());
            Ov011_EndWalking();
            Ov011_FindPathToArea(map->area);
            Ov011_UpdateAmbience(VIEW_ISLAND);
            break;
        }
        map->shownPlace = map->touchedPlace;
        map->shownSignal = map->signal;
        map->shownSlot = map->targetSlot;
    }
    if (Ov011_IsMapScriptIdle()) {
        Ov011_ShowChoiceText();
    }
}

/* One frame: chooses what was touched, if the pen was not on a button, or updates the choice when
 * the code has changed it. */
void Ov011_UpdateChoice(void) {
    MapWork *map = &gOv011_Map;

    if ((Ov011_IsPenLifted() != 0 && Ov011_GetTouchedButton() == 0) || map->updateChoice != 0) {
        Ov011_ChooseSpot(0);
    }
    Ov011_FadeHighlight();
}

/* In the vertical blank: copies a new highlight to video memory, and scrolls the layers. */
void Ov011_LoadHighlight(void) {
    GraphicsLoadRequest load;
    MapWork *map = &gOv011_Map;

    if (gOv011_MapScene.work.highlightFile != 0) {
        GraphicsLoad_Init(&load);
        load.layer = LAYER_BG3;
        load.file = map->highlightFile;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.useExtendedPalette = 1;
        load.x = 0;
        load.y = 0;
        load.extendedSlot = 3;
        load.height = 32;
        load.width = 32;
        if (map->view == VIEW_AREA) {
            load.layer = LAYER_BG0;
            load.left = 0;
            load.right = 64;
            load.height = 64;
            load.width = 64;
            load.top = 0;
            load.bottom = 64;
            load.useArea = 1;
            load.useExtendedPalette = 0;
            load.paletteOffset = 0;
            load.paletteBytes = PALETTE_SIZE;
        }
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        map->highlightFile = 0;
        GX_SetGraphicsMode(1, map->view == VIEW_AREA ? 0 : 3, 0);
    }
    Ov011_ScrollBackgrounds();
}

/* Loads the picture of the island or of the area to BG1. */
void Ov011_LoadBackground(int view) {
    GraphicsLoadRequest load;
    MapWork *map = &gOv011_Map;

    GraphicsLoad_Init(&load);
    load.layer = LAYER_BG1;
    load.x = 0;
    load.y = 0;
    load.width = 64;
    load.height = 64;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 3;
    switch (view) {
    case VIEW_AREA:
        load.file = File_Load(gOv011_BackgroundPaths[map->area], 4, 0);
        load.left = 0;
        load.top = 0;
        load.right = AREA_WIDTH(map->area);
        load.bottom = AREA_HEIGHT(map->area);
        load.useArea = 1;
        break;
    case VIEW_ISLAND:
        load.file = File_Load(ISLAND_BACKGROUND_PATH, 4, 0);
        break;
    }
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}

/* The first text in the window: what to do. */
void Ov011_ShowHelpText(void) {
    MapWork *map = &gOv011_Map;

    Ov000_SetMenuTiles(0x120);
    if (gOv011_MapScene.work.view == VIEW_ISLAND) {
        Ov000_DrawText(GameText_Get(TEXT_TOUCH_AN_AREA), 0);
        Ov000_SetNameColour(NAME_COLOUR);
        Ov000_DrawName(GameText_Get(TEXT_SELECT_AREA));
        map->helpShown = 1;
    } else {
        Ov000_DrawText(GameText_Get(TEXT_TOUCH_AN_AREA), 0);
    }
}
