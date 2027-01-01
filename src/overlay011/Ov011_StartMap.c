#include "game/ov011_core.h"

/* Second step: loads the sprites, sets the buttons and the people up and opens the view. The player
 * is on the island, or where the saved game or the last script says. For a script alone
 * (MapWork.scriptScene) it is always the area Centre. */
int Ov011_StartMap(void) {
    MapFiles files;
    SpriteFiles weekday;
    int x, y;
    MapWork *map = &gOv011_Map;
    Ov000Button *button;
    int i;
    int slot;
    u32 number;

    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS | BG_TILES(4)
        | BG_MAP(28) | BG_WIDTH_512 | BG_HEIGHT_512;
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 2;

    files = gOv011_MapFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&gOv011_Map.personAnimations, &gOv011_Map.personCells, gOv011_Map.personSprites,
        0, 0, ENGINE_MAIN, &files.files[FILES_PERSON], 0, 2 * PALETTE_SIZE,
        gOv011_Map.personLoaded);
    Sprite_DoNothing();
    SpriteSet_Load(&gOv011_Map.buttonAnimations, &gOv011_Map.buttonCells, gOv011_Map.buttonSprites,
        0x2000, 0x40, ENGINE_MAIN, &files.files[FILES_BUTTON], 0, PALETTE_SIZE,
        gOv011_Map.buttonLoaded);
    Sprite_DoNothing();
    SpriteSet_Load(&gOv011_Map.radarAnimations, &gOv011_Map.radarCells, gOv011_Map.radarSprites,
        0x4000, 0x60, ENGINE_MAIN, &files.files[FILES_RADAR], 0, 3 * PALETTE_SIZE,
        gOv011_Map.radarLoaded);
    Sprite_DoNothing();
    SpriteSet_Load(&gOv011_Map.eventAnimations, &gOv011_Map.eventCells, gOv011_Map.eventSprites,
        0xdd80, 0x160, ENGINE_MAIN, &files.files[FILES_EVENT], 0, 2 * PALETTE_SIZE,
        gOv011_Map.eventLoaded);
    weekday = gOv011_WeekdayFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&gOv011_Map.weekdayAnimations, &gOv011_Map.weekdayCells,
        gOv011_Map.weekdaySprites, 0x1d680, 0x40, ENGINE_SUB, &weekday, 0, PALETTE_SIZE,
        gOv011_Map.weekdayLoaded);

    Ov000_ChangeBackground(0, PICTURE_ISLAND, SysWork_GetPartOfDay());
    Ov000_InitWindow();
    Ov000_ShowFinger(1);
    Ov000_RunWindowFree();
    Ov011_LoadHitMap();
    Text_LoadFonts(0x80);
    CardData_SetWork(&gOv011_MapScene.gameText);
    Ov000_InitScripts();
    GameText_Load(gSave.language);

    for (i = 0; i < (u32)BUTTONS; i++) {        /* unsigned to match */
        button = &gOv011_Map.buttons[i];
        Ov000_InitButton(button, gOv011_ButtonPositions[i].x, gOv011_ButtonPositions[i].y,
            gOv011_ButtonSizes[i].x, gOv011_ButtonSizes[i].y);
        Ov000_SetButtonDraw(button, Ov011_DrawButton);
        Ov000_SetButtonAnimation(button, gOv011_ButtonLooks[i].animation,
            gOv011_ButtonLooks[i].frame);
        button->id = (u8)i;                  /* the cast is there to match */
        map->buttonList[i] = button;
    }

    Ov011_CreatePathFinder(&map->pathFinder);
    Ov011_ClearPeople();
    for (slot = 0; slot < PEOPLE; slot++) {
        Ov011_AddPerson();
    }
    Ov011_SetPersonAnimation(0, FIGURE_PLAYER);
    for (slot = 1; slot < PEOPLE; slot++) {
        Ov011_SetPersonAnimation(slot, FIGURE_DUELIST);
        Ov011_SetPersonShown(slot, 0);
        Ov011_SetPersonIcon(slot, ((slot - 1) << 8) + 0xd880, 0);
    }
    VBlank_SetCallback(Ov011_OnVBlank);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Ov000_SetPlace(STORY_PLACE_MAP);
    map->goalDuelist = gSharedState.goalDuelist;
    gSharedState.goalDuelist = 0;

    if (map->scriptScene) {
        map->viewTimer = 0;
        map->area = AREA_CENTRE;
        Ov011_OpenView(VIEW_AREA);
        Ov011_StopHighlight();
        map->step = 0;
        REG_BG2CNT &= ~BGCNT_PRIORITY;
        REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
    } else {
        Duelist_GetPosition(0, &x, &y);
        map->playerArea = Duelist_GetArea(0);
        map->area = map->playerArea;
        if (x == NO_POSITION) {
            map->scroll.x = 0;
            map->scroll.y = FX(25);
            map->islandScroll = map->scroll;
            Ov011_OpenViewWithPlayer(VIEW_ISLAND, 0);
            map->updateChoice = 1;
            Ov011_ChooseSpot(0);
        } else {
            map->playerX = x;
            map->playerY = y;
            map->touchedPlace = 0;
            if (SysWork_GetStoryEvent()->place) {
                number = SysWork_GetStoryEvent()->place;
                if (MapPlace_IsOpen(number)) {
                    map->touchedPlace = Ov011_GetPlaceTarget(number, &x, &y);
                }
                SysWork_GetStoryEvent()->place = 0;
            }
            Ov011_SetTarget(x, y);
            Ov011_ChangeView(VIEW_AREA, 1, 1);
            Ov011_StartHighlight();
        }
    }
    Ov011_ResetWindow();
    Ov011_CentreOnPlayer();
    Ov011_ShowHelpText();
    if (!GetSystemWork()->noFade) {
        Ov000_FadeIn(0, 16);
    }
    return 1;
}
