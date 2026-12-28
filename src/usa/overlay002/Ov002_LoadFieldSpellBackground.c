struct Ov002BoardView;
#include "../game/scene2d.h"

enum { FIELD_PICTURES = 49 };

extern int gOv002_FieldFileNames[];
extern char gOv002_DefaultFieldPathFormat[], gOv002_FieldSpellPathFormat[];

/* Shows the picture of a Field Spell in the middle of the field, or without one (0) the picture of
 * the default field of this duel. The map moves with the chosen layout of the screen. */
void Ov002_LoadFieldSpellBackground(struct Ov002BoardView *unusedBoard, int fieldIdOrIndex) {
    u16 map[24][MAP_COLUMNS];
    GraphicsLoadRequest load;
    char path[0x20];
    u16 *layerMap;
    int layout, dx, dy, row, column;

    layerMap = G2S_GetBG0ScrPtr();
    GraphicsLoad_Init(&load);
    if (fieldIdOrIndex == 0) {
        fieldIdOrIndex = gSharedState.unkb84 % FIELD_PICTURES;
        OS_SPrintf(path, gOv002_DefaultFieldPathFormat, gOv002_FieldFileNames[fieldIdOrIndex]);
    } else {
        OS_SPrintf(path, gOv002_FieldSpellPathFormat, fieldIdOrIndex);
    }
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_BG0;
    load.map = (int)map;
    load.tileOffset = 0x9fc0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 0;
    load.paletteOffset = 7 * EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    layout = -(int)gSave.duelLayout;
    dx = (layout % 2) * 3;
    dy = (layout / 2) * 2;
    row = 6;
    do {
        column = 9;
        do {
            layerMap[dx + column + ((row + dy) << 5)] = map[row][column];
        } while (++column < 26);
    } while (++row < 20);
}
