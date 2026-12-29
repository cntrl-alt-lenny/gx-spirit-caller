#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"

enum { TYPE_COUNT = 20, TYPES_PER_ROW = 10, TILES_PER_TYPE = 4 };

/* Tiles between the pictures of the two files. */
enum { SECOND_PICTURES = 92 };

extern char gOv002_TypeChoiceIconsPath[], gOv002_TypeChoicesPath[]; /* paths of the pictures */

/* Load the tiles of a file, without its map and palette. */
static inline void loadTiles(GraphicsLoadRequest *load, char *path, int tile) {
    GraphicsLoad_Init(load);
    load->file = File_Load(path, 4, 0);
    load->layer = LAYER_DB_BG2;
    load->map = -1;
    load->paletteOffset = -1;
    load->tileOffset = tile * 64;
    GraphicsLoad_Run(load);
    Memory_Free(load->file);
}

/* Draw two rows of ten monster types. A type without its bit uses the pictures of the second file. */
void Ov002_DrawTypeChoices(Ov002Dialog *dialog) {
    GraphicsLoadRequest load;
    int row = dialog->row;
    u16 *map;
    int tile;
    int i;

    tile = row * 26 + 1;
    map = (u16 *)((char *)G2S_GetBG2ScrPtr() + (row << 6));
    MIi_CpuClearFast(0, map, (18 - row) << 6);
    loadTiles(&load, gOv002_TypeChoiceIconsPath, tile);
    loadTiles(&load, gOv002_TypeChoicesPath, tile + SECOND_PICTURES);
    map += 6;
    for (i = 0; i < TYPE_COUNT; i++) {
        int firstTile = (tile + (((~dialog->bits >> (i + 1)) & 1) * SECOND_PICTURES)) | 0x2000;
        u16 *square = map + (i / TYPES_PER_ROW) * 64 + (i % TYPES_PER_ROW) * 2;
        square[0] = firstTile;
        square[1] = firstTile + 1;
        square[32] = firstTile + 2;
        square[33] = firstTile + 3;
        tile += TILES_PER_TYPE;
    }
}
