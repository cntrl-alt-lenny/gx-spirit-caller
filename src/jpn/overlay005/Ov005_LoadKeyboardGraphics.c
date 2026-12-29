#include "../game/ov005_local.h"

extern const SpriteFiles gOv005_ButtonFiles;
extern char gOv005_PathBgUe[], gOv005_PathWfIcons[], gOv005_PathWlIcons[], gOv005_PathBg[],
    gOv005_PathDialogUnite02[], gOv005_PathCursor01[], gOv005_PathCursor02[],
    gOv005_PathCursor03[], gOv005_PathTestEditCursor[], gOv005_PathEditCursorE[];
extern char gOv005_TextBack[];

#define LOAD(path) load.file = File_Load(path, 4, 0)
#define DO_LOAD() \
    GraphicsLoad_Run(&load); \
    Memory_Free(load.file)

/* A word on a button, 32 pixels wide, as a sprite. */
#define DRAW_WORD(word, offset) \
    width = Text_GetWidth(word, 12); \
    Text_Draw(&gTextState, word, (char *)(tiles + (offset)), (32 - width) / 2, 2, 12)
#define WORD_DELETE 0x1c80
#define WORD_OK 0x1b80
#define WORD_BACK 0x1d80

#define QUESTION_TILE 0x37e
#define TEXT_TILE 2

/* Loads and draws everything, and shows it. */
int Ov005_LoadKeyboardGraphics(Keyboard *keyboard) {
    GraphicsLoadRequest load;
    SpriteFiles files;
    char *text;
    u16 *questionMap;
    int k;
    int bgTiles;
    char *tiles = (char *)SUB_OBJ_TILES;
    u16 questionTile;
    u16 textTile;
    int i, j;
    u16 *textMap;
    int width;

    /* The upper screen: the question at the bottom, and the strength of the signal. */
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathBgUe);
    load.layer = LAYER_BG3;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    load.map = 0;
    DO_LOAD();
    questionMap = G2_GetBG2ScrPtr() + MAP_AT(0, 20);
    questionTile = QUESTION_TILE;
    for (i = 0; i < 2 * MAP_COLUMNS; i++) {
        questionMap[i] = questionTile++;
    }
    switch (keyboard->kind) {
    case KEYBOARD_NAME:
    case KEYBOARD_FIRST_NAME:
    case KEYBOARD_CONFIRMED_NAME:
        text = GameText_Get(TEXT_ENTER_NAME);
        break;
    case KEYBOARD_DECK:
        text = GameText_Get(TEXT_ENTER_DECK_NAME);
        break;
    case KEYBOARD_RECIPE:
        text = GameText_Get(TEXT_ENTER_RECIPE_NAME);
        break;
    }
    Text_InitArea(&gTextState, 32, 2);
    bgTiles = (int)G2_GetBG2CharPtr();
    width = Text_GetWidth(text, 12);
    Text_Draw(&gTextState, text, (char *)(bgTiles + QUESTION_TILE * TILE_SIZE),
        (256 - width) / 2, 2, 12);
    GraphicsLoad_Init(&load);
    LOAD(Link_GetKind() == 2 ? gOv005_PathWfIcons : gOv005_PathWlIcons);
    load.map = 0;
    load.layer = LAYER_OBJ;
    load.useExtendedPalette = 1;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    DO_LOAD();

    /* The lower screen, with the text at the top. */
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathBg);
    load.layer = LAYER_DB_BG3;
    load.useExtendedPalette = 1;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.map = 0;
    load.extendedSlot = 3;
    DO_LOAD();
    textMap = G2S_GetBG2ScrPtr() + MAP_AT(7, 0);
    textTile = TEXT_TILE;
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 19; j++) {
            textMap[j] = textTile++;
        }
        textMap += MAP_COLUMNS;
    }
    Ov005_DrawKeyboardText(keyboard);

    /* Its sprites: the words, the dialog, the cursors, the keys and the buttons. */
    text = GameText_Get(TEXT_KEY_DELETE);
    Text_InitArea(&gTextState, 4, 2);
    DRAW_WORD(text, WORD_DELETE);
    text = GameText_Get(TEXT_KEY_OK);
    Text_InitArea(&gTextState, 4, 2);
    if (gSave.language == LANGUAGE_JAPANESE) {
        Text_SetSpacing(&gTextState, 16, 0);
        DRAW_WORD(text, WORD_OK);
        Text_InitArea(&gTextState, 4, 2);
        Text_SetSpacing(&gTextState, 11, 0);
        DRAW_WORD(gOv005_TextBack, WORD_BACK);
        Text_SetSpacing(&gTextState, 0, 0);
    } else {
        DRAW_WORD(text, WORD_OK);
    }
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathDialogUnite02);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xf80;
    load.useExtendedPalette = 0;
    load.paletteOffset = 6 * PALETTE_SIZE;
    DO_LOAD();
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathCursor01);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x100;
    load.paletteOffset = 5 * PALETTE_SIZE;
    DO_LOAD();
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathCursor02);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x300;
    load.paletteOffset = -1;
    DO_LOAD();
    GraphicsLoad_Init(&load);
    LOAD(gOv005_PathCursor03);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0x700;
    load.paletteOffset = -1;
    DO_LOAD();
    GraphicsLoad_Init(&load);
    if (gSave.language == LANGUAGE_JAPANESE) {
        LOAD(gOv005_PathTestEditCursor);
    } else {
        LOAD(gOv005_PathEditCursorE);
    }
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = 0xf00;
    load.paletteOffset = -1;
    DO_LOAD();
    Ov005_DrawKeys(keyboard, PAGE_KANA);
    files = gOv005_ButtonFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&keyboard->animationBank, &keyboard->cellBank, &keyboard->sprite, 0xee80, 0,
        ENGINE_SUB, &files, 1, EXTENDED_PALETTE_SIZE, keyboard->files);
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    return 1;
}
