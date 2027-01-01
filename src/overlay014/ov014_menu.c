/* The menu of the character creation, on the lower screen: a button with the name, arrows to
 * change the hair and the face, and OK. The headings and values are texts on BG2, the buttons and
 * the frame around the chosen one are sprites. */
#include "game/ov014_core.h"

MenuButton gOv014_Buttons[BUTTONS] = {
    { 176,   8,  72, 40, 2, 0, TARGET(ROW_NAME, 0) },
    { 176,  56,  35, 40, 2, 0, TARGET(ROW_HAIR, 0) },
    { 213,  56,  35, 40, 2, 0, TARGET(ROW_HAIR, 1) },
    { 176, 104,  35, 40, 2, 0, TARGET(ROW_FACE, 0) },
    { 213, 104,  35, 40, 2, 0, TARGET(ROW_FACE, 1) },
    {  44, 156, 162, 26, 2, 0, TARGET(ROW_OK, 0) },
};

typedef struct {
    char text[8];
} NumberFormat;
const NumberFormat gOv014_NumberFormat = { "No.%02d" };

/* The sprite set "bottan": one animation whose cells are the buttons. The next cell of each is
 * the pressed button. */
#define BUTTONS_PICTURE_OFFSET 0x3c00
enum {
    CELL_OK = 0,
    CELL_OK_DISABLED = 2,           /* without a name */
    CELL_ARROW_BACK = 3,
    CELL_ARROW_ON = 5,
    CELL_NAME = 7                   /* two for each language */
};
#define ARROW_ON_X 29               /* the arrow is not at the left edge of its picture */

/* The frame around the chosen button is made of large sprites; tiles count in steps of 128. */
enum {
    CURSOR_NAME_TILE = 0,           /* cursor_01: two parts */
    CURSOR_ARROW_TILE = 0x20,       /* cursor_02 */
    CURSOR_OK_TILE = 0x30           /* cursor_03: three parts */
};
#define CURSOR_PART_TILES 16
#define CURSOR_PART_WIDTH 64

/* The three texts: areas of 20 x 5 tiles. */
#define TEXT_COLUMNS 20
#define TEXT_ROWS 5
#define TEXT_WIDTH (TEXT_COLUMNS * 8)
#define TEXT_SIZE (TEXT_COLUMNS * TEXT_ROWS * TILE_SIZE)
#define NAME_TILE 20
#define HAIR_TILE 120
#define FACE_TILE 220

/* Ov014_DrawChoice */
enum { CHOICE_HAIR, CHOICE_FACE };

static inline int getLanguage(void) {
    return gSave.language;
}

static inline void drawCursor(Sprite *sprite, int x, int y, int tile) {
    sprite->attr01 = ATTR01_X(x) | (ATTR01_Y(y) | ATTR01_64X64);
    sprite->attr2 = tile | ATTR2_PRIORITY(2);
    MIi_CpuCopy16(sprite, SpriteList_Add(ENGINE_SUB, 0), SPRITE_SIZE);
}

/* Adds the buttons, and the frame around the chosen one as long as the screen is not touched. */
int Ov014_AddMenuSprites(CharaMakeMenu *menu) {
    int position[2];
    u16 colours[4] = { 0x4080, 0x7e40, 0x7f20, 0x7f60 };
    int cell;
    MenuButton *button;
    int i, j;
    Sprite sprite;

    Ov014_PulseColours(menu, DB_OBJ_PALETTE(0) + 12, colours, 4, 0x600100);

    position[0] = FX(gOv014_Buttons[BUTTON_NAME].x);
    position[1] = FX(gOv014_Buttons[BUTTON_NAME].y);
    button = &gOv014_Buttons[BUTTON_NAME];
    cell = getLanguage() * 2 + CELL_NAME;
    if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    button = &gOv014_Buttons[BUTTON_HAIR_BACK];
    cell = CELL_ARROW_BACK;
    position[0] = FX(button->x);
    position[1] = FX(button->y);
    if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    button = &gOv014_Buttons[BUTTON_HAIR_ON];
    cell = CELL_ARROW_ON;
    position[0] = FX(button->x - ARROW_ON_X);
    position[1] = FX(button->y);
    if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    button = &gOv014_Buttons[BUTTON_FACE_BACK];
    cell = CELL_ARROW_BACK;
    position[0] = FX(button->x);
    position[1] = FX(button->y);
    if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    button = &gOv014_Buttons[BUTTON_FACE_ON];
    cell = CELL_ARROW_ON;
    position[0] = FX(button->x - ARROW_ON_X);
    position[1] = FX(button->y);
    if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    button = &gOv014_Buttons[BUTTON_OK];
    cell = CELL_OK;
    position[0] = FX(button->x);
    position[1] = FX(button->y);
    if (menu->name[0] == 0) {
        cell = CELL_OK_DISABLED;
    } else if (menu->dialog == DIALOG_NONE && Ov014_IsButtonTouched(menu, button)) {
        cell++;
    }
    SpriteList_AddCell(ENGINE_SUB, menu->sprites.sprite->cell + cell * CELL_SIZE, position, 0, 0, 0,
        button->order, button->priority, BUTTONS_PICTURE_OFFSET, 0, 0, 0);

    if (menu->dialog == DIALOG_NONE && Touch_IsHeldRaw() == 0) {
        switch (menu->row) {
        case ROW_NAME:
            button = &gOv014_Buttons[BUTTON_NAME];
            for (i = 0; i < 2; i++) {
                drawCursor(&sprite, button->x - 3 + i * CURSOR_PART_WIDTH, button->y - 3,
                    CURSOR_NAME_TILE + i * CURSOR_PART_TILES);
            }
            break;
        case ROW_HAIR:
            button = &gOv014_Buttons[BUTTON_HAIR_BACK + menu->column];
            drawCursor(&sprite, button->x - 3 - menu->column, button->y - 3, CURSOR_ARROW_TILE);
            break;
        case ROW_FACE:
            button = &gOv014_Buttons[BUTTON_FACE_BACK + menu->column];
            drawCursor(&sprite, button->x - 3 - menu->column, button->y - 3, CURSOR_ARROW_TILE);
            break;
        case ROW_OK:
            button = &gOv014_Buttons[BUTTON_OK];
            for (j = 0; j < 3; j++) {
                drawCursor(&sprite, button->x + j * CURSOR_PART_WIDTH, button->y - 3,
                    CURSOR_OK_TILE + j * CURSOR_PART_TILES);
            }
            break;
        }
    }
    return 1;
}

/* Fades in, runs the menu and fades out again; returns 1 at the end. */
int Ov014_UpdateMenu(CharaMakeMenu *menu) {
    int done = 0;

    switch (menu->state) {
    case MENU_FADE_IN:
        ++menu->timer;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, menu->timer - 16);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, menu->timer - 16);
        if (menu->timer >= 16) {
            menu->state = MENU_RUN;
            menu->timer = 0;
        }
        break;
    case MENU_RUN:
        if (Ov014_ReadMenuInput(menu)) {
            menu->state = MENU_FADE_OUT;
        }
        break;
    case MENU_FADE_OUT:
        ++menu->timer;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -menu->timer);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -menu->timer);
        if (menu->timer >= 16) {
            done = 1;
        }
        break;
    }
    return done;
}

/* Draws the lower screen: background, texts, the tiles of the dialog, and the sprites. */
int Ov014_InitLowerScreen(CharaMakeMenu *menu) {
    GraphicsLoadRequest load;
    char *tiles;
    char *text;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathBg, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0;
    load.useExtendedPalette = 0;
    load.paletteOffset = PALETTE_SIZE;
    load.map = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    {
        u16 *map;
        int tile, y, x;

        map = G2S_GetBG2ScrPtr() + MAP_AT(1, 1);
        tile = NAME_TILE;
        for (y = 0; y < TEXT_ROWS; y++) {
            for (x = 0; x < TEXT_COLUMNS; x++) {
                map[x] = tile;
                tile = (u16)(tile + 1);
            }
            map += MAP_COLUMNS;
        }
    }
    tiles = G2S_GetBG2CharPtr();
    MIi_CpuClearFast(0, tiles + NAME_TILE * TILE_SIZE, TEXT_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    text = GameText_Get(TEXT_NAME);
    Text_Draw(&gTextState, text, tiles + NAME_TILE * TILE_SIZE, 4, 4, 12);
    if (menu->name[0] != 0) {
        int width = Text_GetWidth(menu->name, 12);

        Text_Draw(&gTextState, menu->name, tiles + NAME_TILE * TILE_SIZE,
            (TEXT_WIDTH - width) / 2, 20, 12);
    }

    {
        u16 tile;
        int y, x;
        u16 *map;

        map = G2S_GetBG2ScrPtr() + MAP_AT(1, 7);
        tile = HAIR_TILE;
        for (y = 0; y < TEXT_ROWS; y++) {
            for (x = 0; x < TEXT_COLUMNS; x++) {
                map[x] = tile++;
            }
            map += MAP_COLUMNS;
        }
    }
    Ov014_DrawChoice(menu, CHOICE_HAIR);
    {
        u16 tile;
        int y, x;
        u16 *map;

        map = G2S_GetBG2ScrPtr() + MAP_AT(1, 13);
        tile = FACE_TILE;
        for (y = 0; y < TEXT_ROWS; y++) {
            for (x = 0; x < TEXT_COLUMNS; x++) {
                map[x] = tile++;
            }
            map += MAP_COLUMNS;
        }
    }
    Ov014_DrawChoice(menu, CHOICE_FACE);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathDialogBase, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.tileOffset = 0x2800;
    load.useExtendedPalette = 0;
    load.paletteOffset = 2 * PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathDialogUnite, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x3000;
    load.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(3), PALETTE_SIZE);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathCursor01, 4, 0);
    load.tileOffset = CURSOR_NAME_TILE * 128;
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathCursor02, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = CURSOR_ARROW_TILE * 128;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv014_PathCursor03, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = CURSOR_OK_TILE * 128;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    {
        SpriteFiles files = {
            gOv014_PathBottanNcer, gOv014_PathBottanNanr, gOv014_PathBottanNcgr,
            gOv014_PathBottanNclr
        };

        Sprite_DoNothing();
        SpriteSet_Load(&menu->sprites.animationBank, &menu->sprites.cellBank,
            &menu->sprites.sprite, BUTTONS_PICTURE_OFFSET, 0, ENGINE_SUB, &files, 1,
            EXTENDED_PALETTE_SIZE, menu->sprites.files);
    }
    {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_OBJ);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK)
            | PLANES(PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    }
    return 1;
}

/* The button is touched now; it also becomes the chosen one. */
int Ov014_IsButtonTouched(CharaMakeMenu *menu, MenuButton *button) {
    int x;
    int y;

    Touch_GetPoint(&x, &y);
    if (menu->dialog != DIALOG_NONE) {
        return 0;
    }
    if (Touch_IsHeldRaw() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        menu->column = button->target & 0xff;
        menu->row = (button->target >> 8) & 0xff;
        return 1;
    }
    return 0;
}

/* The player has let go of the touch screen on the button. */
int Ov014_IsButtonReleased(CharaMakeMenu *menu, MenuButton *button) {
    int x;
    int y;

    Touch_GetReleasePoint(&x, &y);
    if (Touch_IsReleased() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}

/* Reads keys and touches, or runs the dialog; returns 1 when the menu ends. */
int Ov014_ReadMenuInput(CharaMakeMenu *menu) {
    int i;
    MenuButton *button;

    switch (menu->dialog) {
    case DIALOG_NONE:
        if (gKeys.held) {
            u32 keys = gKeys.pressed;

            if (keys & KEY_A) {
                return Ov014_PressMenuButton(menu);
            } else if (keys & KEY_UP) {
                /* Without a name OK cannot be chosen. */
                switch (menu->row) {
                case ROW_NAME:
                    if (menu->name[0] == 0) {
                        menu->row = ROW_FACE;
                    } else {
                        menu->row = ROW_OK;
                    }
                    break;
                case ROW_HAIR:
                case ROW_FACE:
                case ROW_OK:
                    --menu->row;
                    break;
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (keys & KEY_DOWN) {
                switch (menu->row) {
                case ROW_NAME:
                case ROW_HAIR:
                    ++menu->row;
                    break;
                case ROW_FACE:
                    if (menu->name[0] == 0) {
                        menu->row = ROW_NAME;
                    } else {
                        menu->row = ROW_OK;
                    }
                    break;
                case ROW_OK:
                    menu->row = ROW_NAME;
                    break;
                }
                PLAY_SOUND(SOUND_CURSOR);
            } else if (keys & (KEY_LEFT | KEY_RIGHT)) {
                if (menu->row != ROW_HAIR && menu->row != ROW_FACE) {
                    break;
                }
                menu->column = 1 - menu->column;
                PLAY_SOUND(SOUND_CURSOR);
            } else if ((keys & KEY_START) && menu->name[0]) {
                if (menu->row < ROW_OK) {
                    menu->row = ROW_OK;
                    PLAY_SOUND(SOUND_CURSOR);
                }
            }
        } else {
            button = gOv014_Buttons;
            for (i = 0; i < BUTTONS; i++, button++) {
                if (Ov014_IsButtonReleased(menu, button)) {
                    return Ov014_PressMenuButton(menu);
                }
            }
        }
        break;
    case DIALOG_RUN:
        if (Ov014_UpdateDialog(&gOv014_Dialog)) {
            menu->dialog = DIALOG_CLOSE;
        }
        Ov014_AddDialogSprites(&gOv014_Dialog);
        break;
    case DIALOG_CLOSE:
        if (Ov014_CloseDialog(&gOv014_Dialog)) {
            if (1 - gOv014_Dialog.answer) {     /* ANSWER_YES */
                return 1;
            }
            menu->dialog = DIALOG_NONE;
        }
        break;
    }
    return 0;
}

/* Presses the chosen button: the name opens the keyboard (and returns 1), the arrows change the
 * hair or the face, OK opens the dialog. */
int Ov014_PressMenuButton(CharaMakeMenu *menu) {
    switch (menu->row) {
    case ROW_NAME:
        menu->toKeyboard = 1;
        Ov005_SetKeyboardText(menu->name, KEYBOARD_NAME);
        PLAY_SOUND(SOUND_DECIDE);
        return 1;
    case ROW_HAIR: {
        int hair = gOv014_Player.hair;

        if (menu->column) {
            hair++;
            if (hair > HAIR_KINDS) {
                hair = 1;
            }
        } else {
            hair--;
            if (hair <= 0) {
                hair = HAIR_KINDS;
            }
        }
        gOv014_Player.hair = (u16)hair;
        gOv014_Player.changed = CHANGED_HAIR;
        Ov014_DrawChoice(menu, CHOICE_HAIR);
        PLAY_SOUND(SOUND_DECIDE);
        break;
    }
    case ROW_FACE: {
        int face = gOv014_Player.face;

        if (menu->column) {
            face++;
            if (face > FACE_KINDS) {
                face = 1;
            }
        } else {
            face--;
            if (face <= 0) {
                face = FACE_KINDS;
            }
        }
        gOv014_Player.face = (u16)face;
        gOv014_Player.changed = CHANGED_FACE;
        Ov014_DrawChoice(menu, CHOICE_FACE);
        PLAY_SOUND(SOUND_DECIDE);
        break;
    }
    case ROW_OK:
        if (menu->name[0]) {
            Ov014_OpenDialog(&gOv014_Dialog);
            menu->dialog = DIALOG_RUN;
            PLAY_SOUND(SOUND_DECIDE);
        }
        break;
    }
    return 0;
}

/* Draws "Hair" or "Face" and the number of the chosen one. */
void Ov014_DrawChoice(CharaMakeMenu *menu, int which) {
    int tile = 0;
    u16 number = 0;
    int message = 0;
    NumberFormat format = gOv014_NumberFormat;
    char buffer[8];
    char *tiles;
    char *text;
    int x;

    switch (which) {
    case CHOICE_HAIR:
        tile = HAIR_TILE;
        number = (int)gOv014_Player.hair;
        message = TEXT_HAIR;
        break;
    case CHOICE_FACE:
        number = (int)gOv014_Player.face;
        message = TEXT_FACE;
        tile = FACE_TILE;
        break;
    }
    tiles = G2S_GetBG2CharPtr() + tile * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, TEXT_SIZE);
    Text_InitArea(&gTextState, TEXT_COLUMNS, TEXT_ROWS);
    text = GameText_Get(message);
    Text_Draw(&gTextState, text, tiles, 4, 4, 12);
    OS_SPrintf(buffer, format.text, number);
    x = Text_GetWidth(buffer, 12);
    x = (TEXT_WIDTH - x) / 2;
    Text_Draw(&gTextState, buffer, tiles, x, 20, 12);
}
