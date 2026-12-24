#include "../game/ov011_core.h"

/* Third step, once a frame until the scene ends. */
int Ov011_UpdateMap(void) {
    MapWork *map = &gOv011_Map;
    int over = 0;

    gOv000_DefaultCamera.flags |= 0x40;
    Ov011_UpdateGoal();
    if (data_ov011_021d3f20.work.view == VIEW_AREA) {
        Ov011_UpdateRadar();
        Ov011_DrawRadar();
    }
    Ov011_AnimateEvents();
    Ov011_MovePlayer();
    Ov011_SortPeople();
    Ov011_DrawPeople();
    Ov011_UpdateButtons();
    Ov011_ReadInput();
    switch (map->phase) {
    case PHASE_ARRIVAL:
        over = Ov011_UpdateArrival();
        break;
    case PHASE_CHOOSING:
        over = Ov011_UpdateChoosing();
        break;
    }
    Ov011_UpdateScript();
    Ov011_UpdateScroll();
    Ov011_ZoomIntoArea(map->viewTimer);
    Ov000_UpdateStory();
    Ov011_DrawWeekday();
    Ov011_UpdateTimeBar();
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    Ov000_UpdateScreens();
    return over;
}

/* Frees most of what Ov011_StartMap loaded. */
void Ov011_FreeMap(void) {
    VBlank_ClearCallback();
    Ov000_FreeBlockList();
    Ov011_FreeHitMap();
    Ov000_FreePath(data_ov011_021d3f20.work.path);
    SpriteSet_Free(data_ov011_021d3f20.work.personAnimations, gOv011_PersonSprites,
        gOv011_PersonLoaded);
    SpriteSet_Free(data_ov011_021d3f20.work.buttonAnimations, gOv011_ButtonSprites,
        gOv011_ButtonLoaded);
    SpriteSet_Free(data_ov011_021d3f20.work.weekdayAnimations, gOv011_WeekdaySprites,
        gOv011_WeekdayLoaded);
    Ov000_FreeWindow();
    Ov011_FreeWalkGrid();
    GameText_Free();
    Text_FreeFonts();
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
}

void Ov011_GoToRoom(void) {
    gSharedState.result = RESULT_ROOM;
    gSharedState.choice = 0;
}

/* Last step: keeps the position of the player and tells main what comes next. The way home to the
 * room takes time, too. */
int Ov011_FinishMap(void) {
    MapWork *map = &gOv011_Map;

    switch (data_ov011_021d3f20.work.view) {
    case VIEW_ISLAND:
        Duelist_SetPosition(0, NO_POSITION, NO_POSITION);
        break;
    case VIEW_AREA:
        Duelist_SetPosition(0, map->playerX, map->playerY);
        break;
    }
    SysWork_SetArea(map->playerArea);
    if (Ov000_IsButtonChosen(&map->buttons[BUTTON_PDA])) {
        gSharedState.result = RESULT_PDA_MENU;
        gSharedState.choice = Ov000_GetMenuChoice();
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DORM]) || SysWork_GetNextScene() == 4) {
        SysWork_AddTime(Ov011_GetWalkingTime(Ov011_GetAreaDistance(map->playerArea, AREA_WEST),
            VIEW_ISLAND));
        SysWork_SetNextScene(0);
        map->view = VIEW_AREA;
        map->playerArea = AREA_WEST;
        map->area = map->playerArea;
        Ov011_PutPlayerAtRedDorm();
        Duelist_SetPosition(0, map->playerX, map->playerY);
        SysWork_SetArea(map->area);
        Ov011_GoToRoom();
        Ov011_UpdateAmbience(VIEW_ISLAND);
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DISK])) {
        gSharedState.result = RESULT_DUELIST_MENU;
        gSharedState.choice = Ov000_GetMenuChoice();
    } else if (Ov011_GetSlotKind(map->targetSlot) == SLOT_PLACE) {
        switch (Ov011_GetSlotPlace(map->targetSlot)) {
        case PLACE_DUEL_ACADEMY:
            gSharedState.result = RESULT_ACADEMY;
            gSharedState.choice = 0;
            break;
        case PLACE_RED_DORM:
            Ov011_GoToRoom();
            break;
        }
    }
    Ov011_FreeMap();
    return 1;
}

/* Runs one step of the scene; returns 1 after the last one. The table of scenes points here. */
int Ov011_RunMapScene(void) {
    SceneStep step = gOv011_MapSteps[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}

/* The same steps for the scene that is only there for a script. */
int Ov011_RunScriptScene(void) {
    SceneStep step;

    data_ov011_021d3f20.work.scriptScene = 1;
    step = gOv011_MapSteps[gSharedState.step];
    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
