#include "../game/scene2d.h"
#include "../game/ov002_dialog.h"

enum { FACES = 6, TILES_PER_FACE = 4 };

/* The pictures of the faces that can be chosen, and of those that cannot. */
extern char gOv002_DiceIconsPath[], gOv002_DiceIconsPath2[];

/* Draw the six die faces below the text. Bits 17 to 22 of self->bits tell which can be chosen. */
void Ov002_DrawDieFaceChoices(Ov002Dialog *self) {
    GraphicsLoadRequest load;
    int row = self->row;
    u16 *map;
    int tile;
    int i;

    tile = row * 26 + 1;
    map = (u16 *)((char *)G2S_GetBG2ScrPtr() + (row << 6));
    MIi_CpuClearFast(0, map, (18 - row) << 6);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_DiceIconsPath, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = tile << 6;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_DiceIconsPath2, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = (tile + FACES * TILES_PER_FACE) << 6;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);

    map += 7;
    for (i = 0; i < FACES; i++) {
        int unavailable = ((u16)(~self->bits >> 16) >> (i + 1)) & 1;
        int firstTile = (tile + unavailable * (FACES * TILES_PER_FACE)) | MAP_PALETTE(2);
        u16 *face = map + i * 3;

        face[MAP_AT(0, 0)] = firstTile;
        face[MAP_AT(1, 0)] = firstTile + 1;
        face[MAP_AT(0, 1)] = firstTile + 2;
        face[MAP_AT(1, 1)] = firstTile + 3;
        tile += TILES_PER_FACE;
    }
}
