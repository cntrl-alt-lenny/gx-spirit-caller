#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"
#include <nitro/mi.h>
#include <nitro/g2.h>

enum { ATTRIBUTE_CHOICES = 6, DISABLED_TILES = 36 };

extern char gOv002_AttributeIconsPath1[], gOv002_AttributeChoicesPath[];

/* Draw the attribute icons, 2 x 2 tiles each. Bit n + 1 of the upper half of bits enables
 * choice n; a disabled one uses the second set of tiles. */
void Ov002_DrawAttributeChoices(Ov002Dialog *self) {
    GraphicsLoadRequest load;
    int row = self->row;
    u16 *map;
    int tile;
    int i;

    tile = row * 26 + 1;
    map = (u16 *)((char *)G2S_GetBG2ScrPtr() + (row << 6));
    MIi_CpuClearFast(0, map, (18 - row) << 6);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_AttributeIconsPath1, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = tile << 6;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_AttributeChoicesPath, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = (tile + DISABLED_TILES) << 6;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    map += 7;
    for (i = 0; i < ATTRIBUTE_CHOICES; i++) {
        int firstTile = (tile + ((((u16)(~self->bits >> 16) >> (i + 1)) & 1) * DISABLED_TILES))
                | 0x2000;
        u16 *cell = map + i * 3;
        cell[0] = firstTile;
        cell[1] = firstTile + 1;
        cell[32] = firstTile + 2;
        cell[33] = firstTile + 3;
        tile += 4;
    }
}
