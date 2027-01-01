/* The player's room: set-up, one frame, input, drawing and clean-up.
 *
 * The original reaches the members of gOv012_Room through gOv012_GameText, the variable before it.
 * mwccarm does that only in the file that defines both, so these functions belong together. For the
 * same reason some lines use gOv012_Room and others a pointer to it: both are in the original. */
#include "game/card_files.h"
#include "game/ov012_core.h"

CardFiles gOv012_GameText = {0};
RoomStorage gOv012_Room = {0};

static inline Vec3 getPathPoint(const CurvePath *path, int time) {
    Vec3 point;

    Ov000_GetPathPoint(&point, path, time);
    return point;
}

/* Moves the camera along its path; it looks at the middle. */
int Ov012_MoveCamera(u16 *timer) {
    Vec3 position;
    position = getPathPoint(gOv012_Room.room.cameraPath, FX(1) - *timer);
    Vec3 middle = {0, 0, 0};

    Ov000_SetCameraView(middle, position);
    --*timer;
    return 1;
}

/* Sets up two cameras. The first one gets a path that goes round the middle eight times and rises
 * by 1 each time. */
void Ov012_InitCameras(void) {
    Room *room = &gOv012_Room.room;
    CameraPoints points;
    Vec3 point;
    u32 j;
    int i, height;

    Ov000_ChooseCamera(&gOv012_Room.room.camera);
    Ov000_InitCamera(0, 0);
    Ov000_SetCameraPosition(0, 0, FX(10));
    Ov000_SetCameraTarget(0, 0, 0);
    points = gOv012_CameraPoints;
    Ov000_CreatePath(&gOv012_Room.room.cameraPath);
    for (i = 0, height = 0; i < 8; i++, height += FX(1)) {
        for (j = 0; j < CAMERA_POINTS; j++) {
            point = points.points[j];
            point.y += height;
            Ov000_AddPathPoint(room->cameraPath, point, FX(1));
        }
    }
    Ov000_FinishPath(room->cameraPath, PATH_SMOOTH);
    Ov000_SetCameraCallback(Ov012_MoveCamera);

    Ov000_ChooseCamera(&room->camera2);
    Ov000_InitCamera(0, 1);
    Ov000_SetCameraPosition(0, 0, FX(10));
    Ov000_SetCameraTarget(0, 0, 0);
}

/* First step: clears the state and sets video memory, both engines and the 3D engine up. */
int Ov012_InitRoom(void) {
    Fill32(0, &gOv012_Room.room, sizeof(Room));
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    Ov000_InitScreens();

    G3X_InitMtxStack();
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    GX_SetGraphicsMode(1, 0, 0);
    Ov000_ShowPlanes(SCREEN_MAIN, PLANE_BG1 | PLANE_OBJ);
    /* Toon shading (not highlight), antialiasing, no alpha test, alpha blending. */
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    REG_VIEWPORT = 0xbfff0000;                  /* 256 x 192 */
    NNS_FndInitAllocatorForExpHeap(&gOv012_Room.room.allocator, gMemoryState.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x10000, 1);

    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0 | PLANE_OBJ);
    REG_POWCNT1 &= ~LCD_SWAP;
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);

    Ov000_ClearBackground();
    CardData_SetWork(&gOv012_GameText);
    Ov000_ClearBlockList();
    SpriteList_Create(ENGINE_MAIN);
    SpriteList_Create(ENGINE_SUB);
    NNS_G3dGlbInit();
    gOv012_Room.room.shownObject = 255;
    gOv012_Room.room.scrollX = 0;
    gOv012_Room.room.scrollY = 0;
    return 1;
}

/* The outline that blinks around the object that was just chosen; counts its frames. */
void Ov012_DrawOutline(void) {
    Room *room = &gOv012_Room.room;
    OutlinePositions positions = gOv012_OutlinePositions;
    /* These six bytes are inside gOv012_ButtonSizes, but the original counts from here. */
    OutlineAnimations outlines = *(OutlineAnimations *)((char *)gOv012_ButtonAnimations + 0x24);
    int position[2];
    int object = gOv012_Room.room.object;
    int index = object - 1;

    if (object == OBJECT_NONE) {
        return;
    }
    if (room->outline == 0) {
        return;
    }
    if (room->outline < 255) {
        room->outline++;
    }
    position[0] = FX(positions.points[index].x);
    position[1] = FX(positions.points[index].y);
    Ov012_AddSprites(outlines.animations[index], FRAME_RUNNING, 0, 16, position, 0);
}

/* Loads the hit map: a picture that is never shown, its colours are the numbers of the objects. */
void Ov012_LoadHitMap(void) {
    Room *room = &gOv012_Room.room;
    RoomPaths files = gOv012_HitMapPaths;
    const char *path;

    if (gOv012_Room.room.hitMap != 0) {
        Memory_FreeBlock(room->hitMap);
    }
    switch (room->view) {
    case VIEW_ROOM:
        path = files.paths[0];
        break;
    case VIEW_MAP:
        path = files.paths[room->object];
        break;
    }
    room->hitMap = File_Load(path, 4, 0);
    room->hitMapTiles = GraphicsFile_GetBackgroundTiles(room->hitMap);
}

void Ov012_FreeHitMap(void) {
    Room *room = &gOv012_Room.room;

    if (gOv012_Room.room.hitMap == 0) {
        return;
    }
    Memory_FreeBlock(room->hitMap);
}

/* The object at a point: the colour of the hit map there. */
int Ov012_GetObjectAt(int x, int y) {
    Room *room = &gOv012_Room.room;
    int row = y >> 3;
    int column = x & 7;
    int line = y & 7;
    int odd = column & 1;

    switch (gOv012_Room.room.view) {
    case VIEW_ROOM: {               /* 32 tiles in a row, four bits for a pixel */
        int offset = (line << 2) + (column >> 1);
        u8 *tile = room->hitMapTiles + (((x >> 3) + (row << 5)) << 5);
        int pixels = tile[offset];

        return (pixels >> (odd << 2)) & 15;
    }
    case VIEW_MAP: {                /* 64 tiles in a row, eight bits for a pixel */
        u8 *tile = room->hitMapTiles + (((x >> 3) + (row << 6)) << 6) + (line << 3);

        return tile[column] & 15;
    }
    default:
        return OBJECT_NONE;
    }
}

/* Shows the picture of the chosen object on the upper screen, at once or with a fade. */
void Ov012_ShowObjectPicture(int atOnce) {
    Room *room = &gOv012_Room.room;

    if (atOnce != 0) {
        int partOfDay = SysWork_GetPartOfDay();

        Ov000_SetBackground(room->object, PICTURE_ROOM, partOfDay);
    } else {
        int partOfDay = SysWork_GetPartOfDay();

        Ov000_ChangeBackground(room->object, PICTURE_ROOM, partOfDay);
    }
}

/* Takes the object under the pen, or the one that the cross keys have set, and shows it: its
 * highlight, its text and its picture. */
void Ov012_UpdateChosenObject(void) {
    Room *room = &gOv012_Room.room;
    int object;
    int x, y;

    if ((Touch_IsHeld() && !Ov012_GetPressedButton())
            || (gKeys.pressed & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
            || room->redraw) {
        Touch_GetPoint(&x, &y);
        x = (room->scrollX >> 12) + x;
        y = (room->scrollY >> 12) + y;
        if ((gKeys.pressed & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
                || room->redraw) {
            object = room->object;
        } else {
            object = Ov012_GetObjectAt(x, y);
            switch (room->view) {
            case VIEW_ROOM:
                room->object = object;
                break;
            case VIEW_MAP:
                room->mapObject = object;
                break;
            }
        }
        if (room->shownObject != object) {
            RoomPaths highlights = gOv012_HighlightPaths;
            MapPicturePaths mapPictures = gOv012_MapPicturePaths;

            room->shownObject = object;
            Ov000_HidePlanes(SCREEN_MAIN, PLANE_BG0);
            room->unk160 = 0;
            if (object != OBJECT_NONE) {
                switch (room->view) {
                case VIEW_ROOM:
                    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS
                        | BG_TILES(1) | BG_MAP(31);
                    room->highlight = File_Load(highlights.paths[object - 1], 4, 0);
                    break;
                case VIEW_MAP:
                    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_WIDTH_512
                        | BG_SLOT_PLUS_2 | BG_TILES(1);
                    /* paths[room->object - 1] does not match */
                    room->highlight =
                        File_Load((mapPictures.paths - 1)[room->object][object - 1], 4, 0);
                    break;
                }
                if (Ov000_IsScriptDone()) {
                    Ov000_DrawText(GameText_Get(TEXT_OBJECTS + room->object), 0);
                }
            }
            if (room->redraw == REDRAW_AT_ONCE) {
                Ov000_SetBackground(object, PICTURE_ROOM, SysWork_GetPartOfDay());
            } else {
                Ov012_ShowObjectPicture(0);
            }
        }
    }
    room->redraw = REDRAW_NONE;
}

/* In the vertical blank: puts the highlight, if there is a new one, into BG0. */
void Ov012_LoadHighlight(void) {
    Room *room = &gOv012_Room.room;
    GraphicsLoadRequest load;

    if (gOv012_Room.room.highlight == 0) {
        return;
    }
    GraphicsLoad_Init(&load);
    load.layer = LAYER_BG0;
    load.file = room->highlight;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    load.useExtendedPalette = 1;
    load.x = 0;
    load.y = 0;
    load.extendedSlot = 2;
    if (room->view == VIEW_MAP) {
        load.layer = LAYER_BG0;
        load.height = 64;
        load.left = 0;
        load.right = 64;
        load.width = 64;
        load.top = 0;
        load.bottom = 64;
        load.useArea = 1;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
    }
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    room->highlight = 0;
    Ov000_ShowPlanes(SCREEN_MAIN, PLANE_BG0);
    GX_SetGraphicsMode(1, 0, 0);
}

/* Loads the background of the lower screen; the one of the room depends on the part of the day. */
void Ov012_LoadBackground(int view) {
    GraphicsLoadRequest load;
    RoomPaths files;
    char path[0x20];
    Room *room = &gOv012_Room.room;
    int partOfDay = SysWork_GetPartOfDay();

    files = gOv012_BackgroundPaths;
    GraphicsLoad_Init(&load);
    load.layer = LAYER_BG1;
    load.x = 0;
    load.y = 0;
    load.width = 64;
    load.height = 64;
    load.extendedSlot = 3;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    if (view != VIEW_ROOM) {
        if (view == VIEW_MAP) {
            load.file = File_Load(files.paths[room->object], 4, 0);
            load.left = 0;
            load.right = 64;
            load.top = 0;
            load.bottom = 64;
            load.useArea = 1;
        }
    } else {
        OS_SPrintf(path, files.paths[0], partOfDay + 0xa);  /* a, b or c */
        load.file = File_Load(path, 4, 0);
    }
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}

static inline int setButtonAnimation(Ov000Button *button, const ButtonAnimation *from) {
    u8 animation = from->animation;

    Ov000_SetButtonAnimation(button, animation, from->frame);
    return animation;
}

/* Second step: layers, background, sprites, the window of overlay 0, the mail button, the cameras
 * and the music. */
int Ov012_StartRoom(void) {
    Room *room = &gOv012_Room.room;
    RoomSpriteFiles files;
    SpriteFiles weekdayFiles;
    int i;
    Ov000Button *button;
    u8 animation;

    Ov000_AddBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
    Ov000_SetBrightness(SCREEN_MAIN, -16);
    Ov000_AddBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
    Ov000_SetBrightness(SCREEN_SUB, -16);
    Ov000_UpdateScreens();
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS | 0x10 | BG_MAP(30);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    Ov012_LoadBackground(gOv012_Room.room.view);

    files = gOv012_RoomFiles.sprites;
    Sprite_DoNothing();
    SpriteSet_Load(&gOv012_Room.room.animations[0], &gOv012_Room.room.cells[0], gOv012_Room.room.sprites, 0, 0,
        ENGINE_MAIN, &files.files[0], 0, 0x3e, gOv012_Room.room.loaded);
    Sprite_DoNothing();
    SpriteSet_Load(&gOv012_Room.room.animations[1], &gOv012_Room.room.cells[1], gOv012_Room.room.personSprites,
        0x3ac0, 0x3e, ENGINE_MAIN, &files.files[1], 0, 2 * PALETTE_SIZE,
        gOv012_Room.room.personLoaded);
    Sprite_DoNothing();
    SpriteSet_Load(&gOv012_Room.room.animations[2], &gOv012_Room.room.cells[2], gOv012_Room.room.mapButtonSprites,
        0x5ac0, 0x7e, ENGINE_MAIN, &files.files[2], 0, PALETTE_SIZE,
        gOv012_Room.room.mapButtonLoaded);
    weekdayFiles = gOv012_WeekdayFiles.weekday;
    Sprite_DoNothing();
    SpriteSet_Load(&gOv012_Room.room.weekdayAnimations, &gOv012_Room.room.weekdayCells,
        gOv012_Room.room.weekdaySprites, 0x1d680, 0x40, ENGINE_SUB, &weekdayFiles, 0, PALETTE_SIZE,
        gOv012_Room.room.weekdayLoaded);

    Ov000_InitScripts();
    GameText_Load(gSave.language);
    Ov000_InitWindow();
    Ov000_HideTimeBar(1);
    Ov000_ShowFinger(1);
    Ov000_SetWindowFlag13(1);
    Ov000_OpenWindow();
    Ov000_SetNameColour(NAME_COLOUR);
    Ov000_RunWindowFree();
    Ov000_SetMenuPlanes(PLANE_BG2 | PLANE_BG3);
    Ov000_SetMenuTiles(0x120);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;

    Ov012_LoadHitMap();
    if (gSharedState.result == OBJECT_DOOR && GetSystemWork()->keepMusic == 0) {
        PLAY_SOUND(SOUND_DOOR);
    }
    if (gSharedState.result == OBJECT_DOOR) {
        gSharedState.result = OBJECT_NONE;
    }
    room->object = gSharedState.result;
    room->redraw = REDRAW_AT_ONCE;
    Ov012_UpdateChosenObject();
    Text_LoadFonts(0x80);

    room->mailSoundDelay = MAIL_SOUND_DELAY;
    room->newMail = Mail_TakeNew();
    button = room->buttons;
    for (i = 0; (u32)i < BUTTONS; i++, button++) {
        Ov000_InitButton(button, gOv012_ButtonPositions[(u32)i][0],
            gOv012_ButtonPositions[(u32)i][1], gOv012_ButtonSizes.sizes[(u32)i][0],
            gOv012_ButtonSizes.sizes[(u32)i][1]);
        Ov000_SetButtonDraw(button, gOv012_ButtonCallbacks[(u32)i]);
        animation = setButtonAnimation(button, &gOv012_ButtonAnimations[(u32)i]);
        button->id = i;
        room->buttonList[(u32)i] = button;
        if (Mail_HasUnread() == 0) {
            Ov000_SetButtonActive(button, 0);
            Ov000_ShowButton(button, 0);
        } else if (room->newMail == 0) {
            Ov000_SetButtonAnimation(button, animation, 0);      /* it stands still */
        }
    }

    VBlank_SetCallback(Ov012_OnVBlank);
    Ov012_InitCameras();
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Ov000_SetPlace(STORY_PLACE_ROOM);
    if (GetSystemWork()->keepMusic != 0) {
        GetSystemWork()->keepMusic = 0;
    } else {
        gSharedState.lastMusic = gSharedState.music;
        gSharedState.music = MUSIC_ROOM;
        Sound_PlayMusic(MUSIC_ROOM, 1, 0, -1);
    }
    Ov000_StopEffect(SCREEN_MAIN);
    /* If a menu opens again, Ov012_UpdateRoom fades in when it is ready. */
    if (GetSystemWork()->noFade == 0 && (gSharedState.result == OBJECT_NONE
            || gSharedState.choice == 0)) {
        Ov000_FadeIn(0, 16);
    } else {
        Ov000_AddBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
        Ov000_SetBrightness(SCREEN_SUB, -16);
        Ov000_AddBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        Ov000_SetBrightness(SCREEN_MAIN, -16);
        Ov000_UpdateScreens();
    }
    return 1;
}

/* Adds the sprites of an animation of Room_Obj: one frame of it, or it runs (FRAME_RUNNING). */
void Ov012_AddSprites(int animation, int frame, int priority, int order, int *position, int mode) {
    CellAnimation *sprite = gOv012_Room.room.sprites[animation];

    if (frame != FRAME_RUNNING) {
        CellAnimation_SetFrame(sprite, frame & 0xffff);
    }
    SpriteList_AddCell(ENGINE_MAIN, sprite->cell, position, 0, 0, 0, order, priority, 0, 0, mode, 0);
    if (frame == FRAME_RUNNING) {
        CellAnimation_SetActive(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}

/* The button that is pressed, if any. */
Ov000Button *Ov012_GetPressedButton(void) {
    Ov000Button *button = gOv012_Room.room.buttons;
    int i;

    for (i = 0; i < BUTTONS; i++) {
        if (Ov000_IsButtonPressed(button)) {
            return button;
        }
        button++;
    }
    return 0;
}

/* The callback of the mail button. It is one pixel lower while it is pressed. */
int Ov012_DrawMailButton(Ov000Button *button) {
    int position[2];
    int pressed = 0;

    position[0] = FX(button->x);
    position[1] = FX(button->y);
    if (button->state == BUTTON_PRESSED) {
        pressed = 1;
    }
    if (Ov000_IsButtonChosen(button)) {
        Ov012_AddSprites(button->animation + 1, button->frame, 2, 16, position, 0);
    } else if (pressed) {
        position[1] += FX(1);
        Ov012_AddSprites(button->animation, button->frame, 2, 16, position, 0);
    } else {
        Ov012_AddSprites(button->animation, button->frame, 2, 16, position, 0);
    }
    return 0;
}

/* Lifting the pen from the chosen object, or the A button, opens it; the cross keys go to another
 * one. */
void Ov012_ReadInput(void) {
    Room *room = &gOv012_Room.room;
    NextObjects nextObjects = gOv012_NextObjects;
    int x, y;

    if (Touch_IsReleased() && !Ov012_GetPressedButton()) {
        int touched;

        Touch_GetPoint(&x, &y);
        x += room->scrollX >> 12;
        y += room->scrollY >> 12;
        touched = Ov012_GetObjectAt(x, y);
        if (!room->object) {
            return;
        }
        if (room->object != touched) {
            return;
        }
        room->outline = 1;
        room->step++;
        if (gOv012_Room.room.object == OBJECT_DOOR) {
            PLAY_SOUND(SOUND_DOOR);
        } else {
            PLAY_SOUND(SOUND_DECIDE);
        }
    } else {
        u32 keys = gKeys.pressed;

        if (keys & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)) {
            /* next[room->object - 1] does not match */
            if (!room->object) {
                room->object = OBJECT_DOOR;
            } else if (keys & KEY_UP) {
                room->object = (nextObjects.next - 1)[room->object][NEXT_UP];
            } else if (keys & KEY_DOWN) {
                room->object = (nextObjects.next - 1)[room->object][NEXT_DOWN];
            } else if (keys & KEY_RIGHT) {
                room->object = (nextObjects.next - 1)[room->object][NEXT_RIGHT];
            } else if (keys & KEY_LEFT) {
                room->object = (nextObjects.next - 1)[room->object][NEXT_LEFT];
            }
            PLAY_SOUND(SOUND_CURSOR);
        } else {
            if (!(keys & KEY_A)) {
                return;
            }
            if (!room->object) {
                return;
            }
            room->outline = 1;
            room->step++;
            if (gOv012_Room.room.object == OBJECT_DOOR) {
                PLAY_SOUND(SOUND_DOOR);
            } else {
                PLAY_SOUND(SOUND_DECIDE);
            }
        }
    }
}

/* The icons in the computer menu: "Wireless Duel" has one, both lines about Nintendo WFC have the
 * other. */
void Ov012_DrawMenuIcons(void) {
    Room *room = &gOv012_Room.room;
    int i, animation;
    int position[2];

    if (gOv012_Room.room.object != OBJECT_COMPUTER) {
        return;
    }
    if (Ov000_GetMenuPhase() != MENU_PHASE_READY && Ov000_GetMenuPhase() != MENU_PHASE_CHOSEN
            && Ov000_GetMenuPhase() != MENU_PHASE_OPENS) {
        return;
    }
    for (i = 0; i < MENU_ICONS; i++) {
        position[0] = FX(room->icons[i].x);
        position[1] = FX(room->icons[i].y);
        switch (i) {
        case 0:
            animation = ANIMATION_ICON_WIRELESS;
            break;
        case 1:
        case 3:
            animation = ANIMATION_ICON_WIFI;
            break;
        case 2:
            continue;
        }
        Ov012_AddSprites(animation, FRAME_RUNNING, 0, 16, position, 0);
    }
}

/* Finds the places of these icons: left of each choice, which stands in the middle. It takes the
 * number of the heading for that of the choices; in the table they are the same. */
void Ov012_PlaceMenuIcons(int size, int menu) {
    char line[0x40];
    Room *room;
    const MenuLayout *layout;
    int i;

    layout = &gOv000_MenuLayouts[size];
    room = &gOv012_Room.room;
    for (i = 0; i < MENU_ICONS; i++) {
        Ov000_CopyLine(GameText_Get(gOv012_ObjectMenus[menu].heading + TEXT_ROOM_CHOICES), i,
            line);
        room->icons[i].x = Ov000_FindCentredX(line, 12, 256) - 10;
        room->icons[i].y = layout->choices[i].y + 6;
    }
}

/* Third step: one frame. Returns 1 when the scene is over. */
int Ov012_UpdateRoom(void) {
    Room *room = &gOv012_Room.room;
    int done = 0;
    int i;
    int index, size, result;
    char *heading, *choices;
    const RoomMenu *menus;
    Ov000Button *button;
    char path[0x24];

    gOv000_DefaultCamera.flags |= 0x40;
    if (gOv012_Room.room.mailSoundDelay) {
        room->mailSoundDelay--;
        if (!room->mailSoundDelay && room->newMail) {
            PLAY_SOUND(SOUND_MAIL);
        }
    }
    Ov012_DrawOutline();

    switch (room->step) {
    case STEP_START:
        if (!Ov000_IsFadeOver()) {
            break;
        }
        Ov000_ShowFinger(1);
        StoryEvent_ClearNextSceneAndPlace();
        StoryEvent_SetTrigger(STORY_TRIGGER_ROOM);
        if (gSharedState.goalDuelist) {
            room->outline = 1;
            room->object = OBJECT_DOOR;
            room->step = STEP_OPEN;
            if (gOv012_Room.room.object == OBJECT_DOOR) {
                PLAY_SOUND(SOUND_DOOR);
            } else {
                PLAY_SOUND(SOUND_DECIDE);
            }
            break;
        }
        if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
            Story_PrepareScript();
            Ov000_StartScript(SysWork_GetStoryEvent()->script);
            Ov000_ShowFinger(0);
            room->step = STEP_STORY;
            break;
        }
        if (gSharedState.result) {
            room->object = gSharedState.result;
            index = room->object - 1;
            if (Ov000_IsScriptDone()) {
                Ov000_DrawText(GameText_Get(TEXT_OBJECTS + room->object), 0);
            }
            if (gSharedState.choice) {
                Ov000_ShowFinger(0);
                menus = gOv012_ObjectMenus;
                size = menus[index].size;
                heading = Ov000_FillInNames(
                    GameText_Get(menus[index].heading + TEXT_ROOM_HEADINGS));
                choices = Ov000_FillInNames(
                    GameText_Get(menus[index].choices + TEXT_ROOM_CHOICES));
                Ov000_OpenMenu(size, heading, choices, 1);
                Ov012_PlaceMenuIcons(size, index);
                Ov000_SetMenuChoice(gSharedState.choice);
                room->step = STEP_MENU_AGAIN;
            } else {
                room->step++;
            }
        } else {
            if (Ov000_IsScriptDone()) {
                Ov000_DrawText(GameText_Get(TEXT_THIS_IS_YOUR_ROOM), 0);
            }
            room->step++;
        }
        break;

    case STEP_MENU_AGAIN:
        if (Ov000_GetMenuPhase() == MENU_PHASE_READY) {
            if (!GetSystemWork()->noFade) {
                Ov000_FadeIn(0, 16);
            }
            room->step = STEP_MENU;
        }
        break;

    case STEP_STORY:
        if (Ov000_IsScriptDone()) {
            if (SysWork_GetNextScene()) {
                Ov012_FadeOut(0);
                room->step = STEP_FADE_OUT;
            } else {
                Ov000_ClearName();
                Ov000_ClearText();
                room->step = STEP_START;
            }
        }
        break;

    case STEP_CHOOSE:
        result = 0;
        for (i = 0, button = room->buttons; i < (u32)BUTTONS; i++, button++) {
            Ov000_UpdateButton(button);
            if (Ov000_IsButtonChosen(button)) {
                result = 1;
                room->mailTimer = 0;
                room->step = STEP_MAIL;
                PLAY_SOUND(SOUND_DECIDE);
                break;
            }
        }
        if (!result) {
            Ov012_ReadInput();
            Ov012_UpdateChosenObject();
        }
        break;

    case STEP_OPEN:
        if (room->outline < OPEN_FRAMES) {
            break;
        }
        index = room->object - 1;
        size = gOv012_ObjectMenus[index].size;
        if (size == -1) {
            if (room->object == OBJECT_DOOR && SysWork_GetTime() == TIME_END_OF_DAY
                    && !GetSystemWork()->staysUp) {
                Ov000_ShowFinger(0);
                Ov000_RunScriptFile(gOv012_PathNoGoOut);
                room->step = STEP_SCRIPT;
            } else {
                Ov012_FadeOut(0);
                room->step = STEP_FADE_OUT;
            }
        } else {
            Ov000_ShowFinger(0);
            if (room->object == OBJECT_COMPUTER) {
                if (Ov000_IsScriptDone()) {
                    Ov000_DrawText(GameText_Get(TEXT_AUTOSAVE), 0);
                }
                heading = Ov000_FillInNames(GameText_Get(TEXT_AUTOSAVE_HEADING));
                choices = Ov000_FillInNames(GameText_Get(TEXT_OK_CANCEL));
                Ov000_OpenMenu(0, heading, choices, 0);
                room->step++;
            } else {
                heading = Ov000_FillInNames(
                    GameText_Get(gOv012_ObjectMenus[index].heading + TEXT_ROOM_HEADINGS));
                choices = Ov000_FillInNames(
                    GameText_Get(gOv012_ObjectMenus[index].choices + TEXT_ROOM_CHOICES));
                Ov000_OpenMenu(size, heading, choices, 1);
                room->step += STEP_MENU - STEP_OPEN;
            }
        }
        room->outline = 0;
        break;

    case STEP_AUTOSAVE:
        if (!Ov000_IsMenuDone()) {
            break;
        }
        if (Ov000_GetMenuChoice() == AUTOSAVE_OK) {
            index = room->object - 1;
            if (Ov000_IsScriptDone()) {
                Ov000_DrawText(GameText_Get(TEXT_OBJECTS + room->object), 0);
            }
            menus = gOv012_ObjectMenus;
            size = menus[index].size;
            heading = Ov000_FillInNames(GameText_Get(menus[index].heading + TEXT_ROOM_HEADINGS));
            choices = Ov000_FillInNames(GameText_Get(menus[index].choices + TEXT_ROOM_CHOICES));
            Ov000_OpenMenu(size, heading, choices, 1);
            Ov012_PlaceMenuIcons(size, index);
            room->step++;
        } else {
            Ov000_DrawText(GameText_Get(TEXT_OBJECTS + room->object), 0);
            Ov000_ShowFinger(1);
            room->step = STEP_CHOOSE;
        }
        break;

    case STEP_MENU:
        Ov012_DrawMenuIcons();
        if (!Ov000_IsMenuDone()) {
            break;
        }
        result = Ov000_GetMenuChoice();
        Ov000_ShowFinger(1);
        if (result) {
            Ov000_ShowFinger(0);
            if (room->object == OBJECT_BED) {
                switch (result) {
                case BED_SAVE:
                    Ov000_RunScriptFile(gOv012_PathSave);
                    room->step = STEP_SCRIPT;
                    break;
                case BED_SLEEP:
                    if (SysWork_CanSleep()) {
                        StoryEvent_SetTrigger(STORY_TRIGGER_SLEEP);
                        if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
                            Story_PrepareScript();
                            Ov000_StartScript(SysWork_GetStoryEvent()->script);
                        } else {
                            Ov000_RunScriptFile(gOv012_PathSleep);
                        }
                    } else {
                        if (GetSystemWork()->staysUp) {
                            /* one of four, by chance */
                            gRandom.seed = gRandom.multiplier * gRandom.seed
                                + gRandom.increment;
                            OS_SPrintf(path, gOv012_PathNoSleepFormat,
                                (u32)(((unsigned long long)(u32)(gRandom.seed >> 32) * 4)
                                    >> 32) + 1);
                        } else {
                            OS_SPrintf(path, gOv012_PathNoSleepYet);
                        }
                        Ov000_RunScriptFile(path);
                    }
                    room->step = STEP_SCRIPT;
                    break;
                }
            } else {
                Ov012_FadeOut(0);
                room->step++;
            }
        } else {
            Ov000_ShowFinger(1);
            room->step = STEP_CHOOSE;
        }
        break;

    case STEP_FADE_OUT:
        if (Ov000_IsFadeOver()) {
            done = 1;
        }
        break;

    case STEP_SCRIPT:
        if (!Ov000_IsScriptDone()) {
            break;
        }
        Ov000_ShowFinger(1);
        if (SysWork_GetNextScene()) {
            Ov012_FadeOut(0);
            room->step = STEP_FADE_OUT;
            break;
        }
        StoryEvent_SetTrigger(STORY_TRIGGER_ROOM);
        if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
            Story_PrepareScript();
            Ov000_StartScript(SysWork_GetStoryEvent()->script);
            Ov000_ShowFinger(0);
            break;
        }
        if (Ov000_IsScriptDone()) {
            Ov000_DrawText(GameText_Get(TEXT_OBJECTS + room->object), 0);
        }
        Ov000_ClearName();
        room->step = STEP_CHOOSE;
        break;

    case STEP_MAIL:
        room->mailTimer++;
        if (room->mailTimer >= MAIL_FRAMES) {
            Ov012_FadeOut(0);
            room->step = STEP_FADE_OUT;
        }
        break;
    }

    i = 0;
    button = room->buttons;
    while (i < (u32)BUTTONS) {
        Ov000_DrawButton(button);
        i++;
        button++;
    }
    Ov000_UpdateStory();
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    Ov000_UpdateScreens();
    return done;
}

/* Frees everything that the scene loaded. */
void Ov012_FreeRoom(void) {
    VBlank_ClearCallback();
    Ov000_FreeBlockList();
    Ov012_FreeHitMap();
    Ov000_FreePath(gOv012_Room.room.unusedPath);
    Ov000_FreePath(gOv012_Room.room.cameraPath);
    Ov000_ResetOwnerAndFreePath(gOv012_Room.room.pathOwner);
    SpriteSet_Free(gOv012_Room.room.animations[0], gOv012_Room.room.sprites, gOv012_Room.room.loaded);
    SpriteSet_Free(gOv012_Room.room.animations[1], gOv012_Room.room.personSprites, gOv012_Room.room.personLoaded);
    SpriteSet_Free(gOv012_Room.room.animations[2], gOv012_Room.room.mapButtonSprites,
        gOv012_Room.room.mapButtonLoaded);
    SpriteSet_Free(gOv012_Room.room.weekdayAnimations, gOv012_Room.room.weekdaySprites,
        gOv012_Room.room.weekdayLoaded);
    GameText_Free();
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
}
