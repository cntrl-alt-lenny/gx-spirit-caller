/* The player's room: set-up, one frame, input, drawing and clean-up.
 *
 * The original reaches the members of gOv012_Room through gOv012_GameText, the variable before it.
 * mwccarm does that only in the file that defines both, so these functions belong together. For the
 * same reason some lines use gOv012_Room and others a pointer to it: both are in the original. */
#include "../game/ov012_core.h"

int gOv012_GameText[15] = {0};
Room gOv012_Room = {0};

static inline Vec3 getPathPoint(const CameraPath *path, int time) {
    Vec3 point;

    func_ov000_021b370c(&point, path, time);
    return point;
}

/* Moves the camera along its path; it looks at the middle. */
int Ov012_MoveCamera(u16 *timer) {
    Vec3 position;
    position = getPathPoint(gOv012_Room.cameraPath, FX(1) - *timer);
    Vec3 middle = {0, 0, 0};

    func_ov000_021aa940(middle, position);
    --*timer;
    return 1;
}

/* Sets up two cameras. The first one gets a path that goes round the middle eight times and rises
 * by 1 each time. */
void Ov012_InitCameras(void) {
    Room *room = &gOv012_Room;
    CameraPoints points;
    Vec3 point;
    u32 j;
    int i, height;

    func_ov000_021aa3d4(&gOv012_Room.camera);
    func_ov000_021aa3e4(0, 0);
    func_ov000_021aa7b8(0, 0, FX(10));
    func_ov000_021aa8ec(0, 0, 0);
    points = gOv012_CameraPoints;
    func_ov000_021b3658(&gOv012_Room.cameraPath);
    for (i = 0, height = 0; i < 8; i++, height += FX(1)) {
        for (j = 0; j < CAMERA_POINTS; j++) {
            point = points.points[j];
            point.y += height;
            func_ov000_021b3668(room->cameraPath, point, FX(1));
        }
    }
    func_ov000_021b3688(room->cameraPath, 1);
    func_ov000_021aa3c0(Ov012_MoveCamera);

    func_ov000_021aa3d4(&room->camera2);
    func_ov000_021aa3e4(0, 1);
    func_ov000_021aa7b8(0, 0, FX(10));
    func_ov000_021aa8ec(0, 0, 0);
}

/* First step: clears the state and sets video memory, both engines and the 3D engine up. */
int Ov012_InitRoom(void) {
    Fill32(0, &gOv012_Room, sizeof(Room));
    func_02005910();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cba8();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    func_ov000_021ab13c();

    G3X_InitMtxStack();
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    GX_SetGraphicsMode(1, 0, 0);
    func_ov000_021ab3dc(0, PLANE_BG1 | PLANE_OBJ);
    /* Toon shading (not highlight), antialiasing, no alpha test, alpha blending. */
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    REG_VIEWPORT = 0xbfff0000;                  /* 256 x 192 */
    NNS_FndInitAllocatorForExpHeap(&gOv012_Room.allocator, data_02104e3c.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x10000, 1);

    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    func_ov000_021ab3dc(1, PLANE_BG0 | PLANE_OBJ);
    REG_POWCNT1 &= ~LCD_SWAP;
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    func_0201d56c(LAYER_OBJ, 2);
    func_0201d56c(LAYER_DB_OBJ, 2);

    func_ov000_021af3d0();
    func_0202ada4(gOv012_GameText);
    func_ov000_021aad74();
    func_02005be0(ENGINE_MAIN);
    func_02005be0(ENGINE_SUB);
    NNS_G3dGlbInit();
    gOv012_Room.shownObject = 255;
    gOv012_Room.scrollX = 0;
    gOv012_Room.scrollY = 0;
    return 1;
}

/* The outline that blinks around the object that was just chosen; counts its frames. */
void Ov012_DrawOutline(void) {
    Room *room = &gOv012_Room;
    OutlinePositions positions = gOv012_OutlinePositions;
    /* These six bytes are inside gOv012_ButtonSizes, but the original counts from here. */
    OutlineAnimations outlines = *(OutlineAnimations *)((char *)gOv012_ButtonAnimations + 0x24);
    int position[2];
    int object = gOv012_Room.object;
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
    Room *room = &gOv012_Room;
    RoomPaths files = gOv012_HitMapPaths;
    const char *path;

    if (gOv012_Room.hitMap != 0) {
        Task_InvokeLocked(room->hitMap);
    }
    switch (room->view) {
    case VIEW_ROOM:
        path = files.paths[0];
        break;
    case VIEW_MAP:
        path = files.paths[room->object];
        break;
    }
    room->hitMap = func_02006bf0(path, 4, 0);
    room->hitMapTiles = func_0201d6bc(room->hitMap);
}

void Ov012_FreeHitMap(void) {
    Room *room = &gOv012_Room;

    if (gOv012_Room.hitMap == 0) {
        return;
    }
    Task_InvokeLocked(room->hitMap);
}

/* The object at a point: the colour of the hit map there. */
int Ov012_GetObjectAt(int x, int y) {
    Room *room = &gOv012_Room;
    int row = y >> 3;
    int column = x & 7;
    int line = y & 7;
    int odd = column & 1;

    switch (gOv012_Room.view) {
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
    Room *room = &gOv012_Room;

    if (atOnce != 0) {
        int partOfDay = func_02013980();

        func_ov000_021af474(room->object, PICTURE_ROOM, partOfDay);
    } else {
        int partOfDay = func_02013980();

        func_ov000_021af3ec(room->object, PICTURE_ROOM, partOfDay);
    }
}

/* Takes the object under the pen, or the one that the cross keys have set, and shows it: its
 * highlight, its text and its picture. */
void Ov012_UpdateChosenObject(void) {
    Room *room = &gOv012_Room;
    int object;
    int x, y;

    if ((func_02006178() && !Ov012_GetPressedButton())
            || (data_02104acc.pressed & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
            || room->redraw) {
        func_020060f4(&x, &y);
        x = (room->scrollX >> 12) + x;
        y = (room->scrollY >> 12) + y;
        if ((data_02104acc.pressed & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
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
            func_ov000_021ab40c(0, PLANE_BG0);
            room->unk160 = 0;
            if (object != OBJECT_NONE) {
                switch (room->view) {
                case VIEW_ROOM:
                    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS
                        | BG_TILES(1) | BG_MAP(31);
                    room->highlight = func_02006bf0(highlights.paths[object - 1], 4, 0);
                    break;
                case VIEW_MAP:
                    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_WIDTH_512
                        | BG_SLOT_PLUS_2 | BG_TILES(1);
                    /* paths[room->object - 1] does not match */
                    room->highlight =
                        func_02006bf0((mapPictures.paths - 1)[room->object][object - 1], 4, 0);
                    break;
                }
                if (func_ov000_021b1340()) {
                    func_ov000_021adc64(func_0202c06c(TEXT_OBJECTS + room->object), 0);
                }
            }
            if (room->redraw == REDRAW_AT_ONCE) {
                func_ov000_021af474(object, PICTURE_ROOM, func_02013980());
            } else {
                Ov012_ShowObjectPicture(0);
            }
        }
    }
    room->redraw = REDRAW_NONE;
}

/* In the vertical blank: puts the highlight, if there is a new one, into BG0. */
void Ov012_LoadHighlight(void) {
    Room *room = &gOv012_Room;
    BackgroundLoad load;

    if (gOv012_Room.highlight == 0) {
        return;
    }
    func_0201d428(&load);
    load.layer = LAYER_BG0;
    load.file = room->highlight;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0x200;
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
    func_0201e564(&load);
    Task_Invoke(load.file);
    room->highlight = 0;
    func_ov000_021ab3dc(0, PLANE_BG0);
    GX_SetGraphicsMode(1, 0, 0);
}

/* Loads the background of the lower screen; the one of the room depends on the part of the day. */
void Ov012_LoadBackground(int view) {
    BackgroundLoad load;
    RoomPaths files;
    char path[0x20];
    Room *room = &gOv012_Room;
    int partOfDay = func_02013980();

    files = gOv012_BackgroundPaths;
    func_0201d428(&load);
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
            load.file = func_02006bf0(files.paths[room->object], 4, 0);
            load.left = 0;
            load.right = 64;
            load.top = 0;
            load.bottom = 64;
            load.useArea = 1;
        }
    } else {
        OS_SPrintf(path, files.paths[0], partOfDay + 0xa);  /* a, b or c */
        load.file = func_02006bf0(path, 4, 0);
    }
    func_0201e564(&load);
    Task_Invoke(load.file);
}

static inline int setButtonAnimation(Ov000Button *button, const ButtonAnimation *from) {
    u8 animation = from->animation;

    func_ov000_021ac428(button, animation, from->frame);
    return animation;
}

/* Second step: layers, background, sprites, the window of overlay 0, the mail button, the cameras
 * and the music. */
int Ov012_StartRoom(void) {
    Room *room = &gOv012_Room;
    RoomSpriteFiles files;
    SpriteFiles weekdayFiles;
    int i;
    Ov000Button *button;
    u8 animation;

    func_ov000_021ab440(0, 0x3f);
    func_ov000_021ab4cc(0, -16);
    func_ov000_021ab440(1, 0x3f);
    func_ov000_021ab4cc(1, -16);
    func_ov000_021ab818();
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS | 0x10 | BG_MAP(30);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    Ov012_LoadBackground(gOv012_Room.view);

    files = gOv012_RoomFiles.sprites;
    func_0201e78c();
    func_0201ef3c(&gOv012_Room.animations[0], &gOv012_Room.cells[0], gOv012_Room.sprites, 0, 0,
        ENGINE_MAIN, &files.files[0], 0, 0x3e, gOv012_Room.loaded);
    func_0201e78c();
    func_0201ef3c(&gOv012_Room.animations[1], &gOv012_Room.cells[1], gOv012_Room.personSprites,
        0x3ac0, 0x3e, ENGINE_MAIN, &files.files[1], 0, 0x40, gOv012_Room.personLoaded);
    func_0201e78c();
    func_0201ef3c(&gOv012_Room.animations[2], &gOv012_Room.cells[2], gOv012_Room.mapButtonSprites,
        0x5ac0, 0x7e, ENGINE_MAIN, &files.files[2], 0, 0x20, gOv012_Room.mapButtonLoaded);
    weekdayFiles = gOv012_WeekdayFiles;
    func_0201e78c();
    func_0201ef3c(&gOv012_Room.weekdayAnimations, &gOv012_Room.weekdayCells,
        gOv012_Room.weekdaySprites, 0x1d680, 0x40, ENGINE_SUB, &weekdayFiles, 0, 0x20,
        gOv012_Room.weekdayLoaded);

    func_ov000_021b1114();
    func_0202c01c(data_02104e6c.language);
    func_ov000_021acddc();
    func_ov000_021acda4(1);
    func_ov000_021aec2c(1);
    func_ov000_021af2e4(1);
    func_ov000_021ad308();
    func_ov000_021adb50(9);
    func_ov000_021ada90();
    func_ov000_021af24c(12);
    func_ov000_021af27c(0x120);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;

    Ov012_LoadHitMap();
    if (data_02103fcc.result == OBJECT_DOOR && SYSTEM_WORK()->keepMusic == 0) {
        PLAY_SOUND(SOUND_DOOR);
    }
    if (data_02103fcc.result == OBJECT_DOOR) {
        data_02103fcc.result = OBJECT_NONE;
    }
    room->object = data_02103fcc.result;
    room->redraw = REDRAW_AT_ONCE;
    Ov012_UpdateChosenObject();
    func_020018b4(0x80);

    room->mailSoundDelay = MAIL_SOUND_DELAY;
    room->newMail = func_0200a39c();
    button = room->buttons;
    for (i = 0; (u32)i < BUTTONS; i++, button++) {
        func_ov000_021ac398(button, gOv012_ButtonPositions[(u32)i][0],
            gOv012_ButtonPositions[(u32)i][1], gOv012_ButtonSizes.sizes[(u32)i][0],
            gOv012_ButtonSizes.sizes[(u32)i][1]);
        func_ov000_021ac450(button, gOv012_ButtonCallbacks[(u32)i]);
        animation = setButtonAnimation(button, &gOv012_ButtonAnimations[(u32)i]);
        button->id = i;
        room->buttonList[(u32)i] = button;
        if (func_0200a3f0() == 0) {
            func_ov000_021ac458(button, 0);
            func_ov000_021ac480(button, 0);
        } else if (room->newMail == 0) {
            func_ov000_021ac428(button, animation, 0);      /* it stands still */
        }
    }

    func_020057e4(Ov012_OnVBlank);
    Ov012_InitCameras();
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    func_ov000_021b2740(1);
    if (SYSTEM_WORK()->keepMusic != 0) {
        SYSTEM_WORK()->keepMusic = 0;
    } else {
        data_02103fcc.lastMusic = data_02103fcc.music;
        data_02103fcc.music = MUSIC_ROOM;
        func_0203737c(MUSIC_ROOM, 1, 0, -1);
    }
    func_ov000_021ab7d4(0);
    /* If a menu opens again, Ov012_UpdateRoom fades in when it is ready. */
    if (SYSTEM_WORK()->noFade == 0 && (data_02103fcc.result == OBJECT_NONE
            || data_02103fcc.choice == 0)) {
        func_ov000_021ab60c(0, 16);
    } else {
        func_ov000_021ab440(1, 0x3f);
        func_ov000_021ab4cc(1, -16);
        func_ov000_021ab440(0, 0x3f);
        func_ov000_021ab4cc(0, -16);
        func_ov000_021ab818();
    }
    return 1;
}

/* Adds the sprites of an animation of Room_Obj: one frame of it, or it runs (FRAME_RUNNING). */
void Ov012_AddSprites(int animation, int frame, int priority, int order, int *position, int mode) {
    CellAnimation *sprite = gOv012_Room.sprites[animation];

    if (frame != FRAME_RUNNING) {
        func_0201e7ac(sprite, frame & 0xffff);
    }
    func_0201e910(ENGINE_MAIN, sprite->cell, position, 0, 0, 0, order, priority, 0, 0, mode, 0);
    if (frame == FRAME_RUNNING) {
        func_0201e798(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}

/* The button that is pressed, if any. */
Ov000Button *Ov012_GetPressedButton(void) {
    Ov000Button *button = gOv012_Room.buttons;
    int i;

    for (i = 0; i < BUTTONS; i++) {
        if (func_ov000_021ac6c8(button)) {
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
    if (func_ov000_021ac680(button)) {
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
    Room *room = &gOv012_Room;
    NextObjects nextObjects = gOv012_NextObjects;
    int x, y;

    if (func_02006160() && !Ov012_GetPressedButton()) {
        int touched;

        func_020060f4(&x, &y);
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
        if (gOv012_Room.object == OBJECT_DOOR) {
            PLAY_SOUND(SOUND_DOOR);
        } else {
            PLAY_SOUND(SOUND_DECIDE);
        }
    } else {
        u32 keys = data_02104acc.pressed;

        if (keys & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)) {
            /* next[room->object - 1] does not match */
            if (!room->object) {
                room->object = OBJECT_DOOR;
            } else if (keys & KEY_UP) {
                room->object = (nextObjects.next - 1)[room->object][0];
            } else if (keys & KEY_DOWN) {
                room->object = (nextObjects.next - 1)[room->object][1];
            } else if (keys & KEY_RIGHT) {
                room->object = (nextObjects.next - 1)[room->object][2];
            } else if (keys & KEY_LEFT) {
                room->object = (nextObjects.next - 1)[room->object][3];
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
            if (gOv012_Room.object == OBJECT_DOOR) {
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
    Room *room = &gOv012_Room;
    int i, animation;
    int position[2];

    if (gOv012_Room.object != OBJECT_COMPUTER) {
        return;
    }
    if (func_ov000_021ae3b8() != 4 && func_ov000_021ae3b8() != 5 && func_ov000_021ae3b8() != 3) {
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

    layout = &data_ov000_021b55c0[size];
    room = &gOv012_Room;
    for (i = 0; i < MENU_ICONS; i++) {
        func_ov000_021ade0c(func_0202c06c(gOv012_ObjectMenus[menu].heading + TEXT_ROOM_CHOICES), i,
            line);
        room->icons[i].x = func_ov000_021adc44(line, 12, 256) - 10;
        room->icons[i].y = layout->choices[i].y + 6;
    }
}

/* Third step: one frame. Returns 1 when the scene is over. */
int Ov012_UpdateRoom(void) {
    Room *room = &gOv012_Room;
    int done = 0;
    int i;
    int index, size, result;
    char *heading, *choices;
    const RoomMenu *menus;
    Ov000Button *button;
    char path[0x24];

    data_ov000_021c7304.flags |= 0x40;
    if (gOv012_Room.mailSoundDelay) {
        room->mailSoundDelay--;
        if (!room->mailSoundDelay && room->newMail) {
            PLAY_SOUND(SOUND_MAIL);
        }
    }
    Ov012_DrawOutline();

    switch (room->step) {
    case STEP_START:
        if (!func_ov000_021ab5ec()) {
            break;
        }
        func_ov000_021aec2c(1);
        func_0201b7bc();
        func_0201c144(4);
        if (data_02103fcc.goalDuelist) {
            room->outline = 1;
            room->object = OBJECT_DOOR;
            room->step = STEP_OPEN;
            if (gOv012_Room.object == OBJECT_DOOR) {
                PLAY_SOUND(SOUND_DOOR);
            } else {
                PLAY_SOUND(SOUND_DECIDE);
            }
            break;
        }
        if (func_0201be58() || func_0201bf0c()) {
            func_0201c64c();
            func_ov000_021b11b8(*func_02018b60());
            func_ov000_021aec2c(0);
            room->step = STEP_STORY;
            break;
        }
        if (data_02103fcc.result) {
            room->object = data_02103fcc.result;
            index = room->object - 1;
            if (func_ov000_021b1340()) {
                func_ov000_021adc64(func_0202c06c(TEXT_OBJECTS + room->object), 0);
            }
            if (data_02103fcc.choice) {
                func_ov000_021aec2c(0);
                menus = gOv012_ObjectMenus;
                size = menus[index].size;
                heading = func_ov000_021b1d54(
                    func_0202c06c(menus[index].heading + TEXT_ROOM_HEADINGS));
                choices = func_ov000_021b1d54(
                    func_0202c06c(menus[index].choices + TEXT_ROOM_CHOICES));
                func_ov000_021ae288(size, heading, choices, 1);
                Ov012_PlaceMenuIcons(size, index);
                func_ov000_021ae320(data_02103fcc.choice);
                room->step = STEP_MENU_AGAIN;
            } else {
                room->step++;
            }
        } else {
            if (func_ov000_021b1340()) {
                func_ov000_021adc64(func_0202c06c(TEXT_THIS_IS_YOUR_ROOM), 0);
            }
            room->step++;
        }
        break;

    case STEP_MENU_AGAIN:
        if (func_ov000_021ae3b8() == MENU_PHASE_READY) {
            if (!SYSTEM_WORK()->noFade) {
                func_ov000_021ab60c(0, 16);
            }
            room->step = STEP_MENU;
        }
        break;

    case STEP_STORY:
        if (func_ov000_021b1340()) {
            if (func_02018b14()) {
                Ov012_FadeOut(0);
                room->step = STEP_FADE_OUT;
            } else {
                func_ov000_021adabc();
                func_ov000_021adafc();
                room->step = STEP_START;
            }
        }
        break;

    case STEP_CHOOSE:
        result = 0;
        for (i = 0, button = room->buttons; i < (u32)BUTTONS; i++, button++) {
            func_ov000_021ac498(button);
            if (func_ov000_021ac680(button)) {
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
            if (room->object == OBJECT_DOOR && func_020190f0() == TIME_END_OF_DAY
                    && !SYSTEM_WORK()->staysUp) {
                func_ov000_021aec2c(0);
                func_ov000_021b12cc(gOv012_PathNoGoOut);
                room->step = STEP_SCRIPT;
            } else {
                Ov012_FadeOut(0);
                room->step = STEP_FADE_OUT;
            }
        } else {
            func_ov000_021aec2c(0);
            if (room->object == OBJECT_COMPUTER) {
                if (func_ov000_021b1340()) {
                    func_ov000_021adc64(func_0202c06c(TEXT_AUTOSAVE), 0);
                }
                heading = func_ov000_021b1d54(func_0202c06c(TEXT_AUTOSAVE_HEADING));
                choices = func_ov000_021b1d54(func_0202c06c(TEXT_OK_CANCEL));
                func_ov000_021ae288(0, heading, choices, 0);
                room->step++;
            } else {
                heading = func_ov000_021b1d54(
                    func_0202c06c(gOv012_ObjectMenus[index].heading + TEXT_ROOM_HEADINGS));
                choices = func_ov000_021b1d54(
                    func_0202c06c(gOv012_ObjectMenus[index].choices + TEXT_ROOM_CHOICES));
                func_ov000_021ae288(size, heading, choices, 1);
                room->step += STEP_MENU - STEP_OPEN;
            }
        }
        room->outline = 0;
        break;

    case STEP_AUTOSAVE:
        if (!func_ov000_021ae380()) {
            break;
        }
        if (func_ov000_021ae3a0() == AUTOSAVE_OK) {
            index = room->object - 1;
            if (func_ov000_021b1340()) {
                func_ov000_021adc64(func_0202c06c(TEXT_OBJECTS + room->object), 0);
            }
            menus = gOv012_ObjectMenus;
            size = menus[index].size;
            heading = func_ov000_021b1d54(func_0202c06c(menus[index].heading + TEXT_ROOM_HEADINGS));
            choices = func_ov000_021b1d54(func_0202c06c(menus[index].choices + TEXT_ROOM_CHOICES));
            func_ov000_021ae288(size, heading, choices, 1);
            Ov012_PlaceMenuIcons(size, index);
            room->step++;
        } else {
            func_ov000_021adc64(func_0202c06c(TEXT_OBJECTS + room->object), 0);
            func_ov000_021aec2c(1);
            room->step = STEP_CHOOSE;
        }
        break;

    case STEP_MENU:
        Ov012_DrawMenuIcons();
        if (!func_ov000_021ae380()) {
            break;
        }
        result = func_ov000_021ae3a0();
        func_ov000_021aec2c(1);
        if (result) {
            func_ov000_021aec2c(0);
            if (room->object == OBJECT_BED) {
                switch (result) {
                case BED_SAVE:
                    func_ov000_021b12cc(gOv012_PathSave);
                    room->step = STEP_SCRIPT;
                    break;
                case BED_SLEEP:
                    if (func_0201be24()) {
                        func_0201c144(8);
                        if (func_0201be58() || func_0201bf0c()) {
                            func_0201c64c();
                            func_ov000_021b11b8(*func_02018b60());
                        } else {
                            func_ov000_021b12cc(gOv012_PathSleep);
                        }
                    } else {
                        if (SYSTEM_WORK()->staysUp) {
                            /* one of four, by chance */
                            data_02102b84.state = data_02102b84.multiplier * data_02102b84.state
                                + data_02102b84.increment;
                            OS_SPrintf(path, gOv012_PathNoSleepFormat,
                                (u32)(((unsigned long long)(u32)(data_02102b84.state >> 32) * 4)
                                    >> 32) + 1);
                        } else {
                            OS_SPrintf(path, gOv012_PathNoSleepYet);
                        }
                        func_ov000_021b12cc(path);
                    }
                    room->step = STEP_SCRIPT;
                    break;
                }
            } else {
                Ov012_FadeOut(0);
                room->step++;
            }
        } else {
            func_ov000_021aec2c(1);
            room->step = STEP_CHOOSE;
        }
        break;

    case STEP_FADE_OUT:
        if (func_ov000_021ab5ec()) {
            done = 1;
        }
        break;

    case STEP_SCRIPT:
        if (!func_ov000_021b1340()) {
            break;
        }
        func_ov000_021aec2c(1);
        if (func_02018b14()) {
            Ov012_FadeOut(0);
            room->step = STEP_FADE_OUT;
            break;
        }
        func_0201c144(4);
        if (func_0201be58() || func_0201bf0c()) {
            func_0201c64c();
            func_ov000_021b11b8(*func_02018b60());
            func_ov000_021aec2c(0);
            break;
        }
        if (func_ov000_021b1340()) {
            func_ov000_021adc64(func_0202c06c(TEXT_OBJECTS + room->object), 0);
        }
        func_ov000_021adabc();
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
        func_ov000_021ac64c(button);
        i++;
        button++;
    }
    func_ov000_021b19c8();
    func_02005e04(ENGINE_MAIN);
    func_02005e04(ENGINE_SUB);
    func_02005c84(ENGINE_MAIN);
    func_02005c84(ENGINE_SUB);
    func_ov000_021ab818();
    return done;
}

/* Frees everything that the scene loaded. */
void Ov012_FreeRoom(void) {
    func_02005898();
    func_ov000_021aad90();
    Ov012_FreeHitMap();
    func_ov000_021b3724(gOv012_Room.unusedPath);
    func_ov000_021b3724(gOv012_Room.cameraPath);
    func_ov000_021aade4(gOv012_Room.unk190);
    func_0201eee8(gOv012_Room.animations[0], gOv012_Room.sprites, gOv012_Room.loaded);
    func_0201eee8(gOv012_Room.animations[1], gOv012_Room.personSprites, gOv012_Room.personLoaded);
    func_0201eee8(gOv012_Room.animations[2], gOv012_Room.mapButtonSprites,
        gOv012_Room.mapButtonLoaded);
    func_0201eee8(gOv012_Room.weekdayAnimations, gOv012_Room.weekdaySprites,
        gOv012_Room.weekdayLoaded);
    func_0202c158();
    func_02005c44(ENGINE_MAIN);
    func_02005c44(ENGINE_SUB);
}
