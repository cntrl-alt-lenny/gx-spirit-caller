#include "../game/ov002_tables.h"
#include "../game/ov002_view.h"

struct Ov002BoardView;
#include "../game/scene2d.h"

enum { FIELD_PICTURES = 49 };

extern char gOv002_DefaultFieldPathFormat[], gOv002_FieldSpellPathFormat[];

/* A zero ID restores the default field. The layout shifts the map by whole tiles. */
void Ov002_LoadFieldSpellBackground(struct Ov002BoardView *unusedBoard, int fieldIdOrIndex) {
    u16 map[24][MAP_COLUMNS];
    GraphicsLoadRequest load;
    char path[0x20];
    u16 *layerMap;
    int layout, dx, dy, row, column;

    layerMap = G2S_GetBG0ScrPtr();
    GraphicsLoad_Init(&load);
    if (fieldIdOrIndex == 0) {
        fieldIdOrIndex = gSharedState.fieldBackground % FIELD_PICTURES;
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
    Memory_Free(load.file);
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
