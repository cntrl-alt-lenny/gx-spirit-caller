#include "../game/background_load.h"
#include "../game/ov002_dialog.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
extern char gOv002_PhaseChoicesBasePath[], gOv002_PhaseDialogPath2[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);

void Ov002_DrawPhaseChoices(Ov002Dialog *self) {
    GraphicsLoadRequest load;
    int tileOffset;
    int i, j, k;

    GraphicsLoad_Init(&load);
    void *t = File_Load(gOv002_PhaseChoicesBasePath, 4, 0);
    load.file = t;
    load.layer = 8;
    load.x = 4;
    load.y = self->row;
    tileOffset = 0xa040;
    load.tileOffset = tileOffset;
    load.extendedSlot = 7;
    load.paletteOffset = 0x800;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv002_PhaseDialogPath2, 4, 0);
    load.layer = 8;
    load.map = (int)&self->work;
    load.tileOffset = tileOffset + 0x1800;
    load.extendedSlot = 7;
    load.paletteOffset = 0x800;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    for (i = 0; i < 7; i++) {
        int offset = i * 4;
        int x = 4 + i * 4;
        if ((self->bits >> i) & 1) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    u16 *map = (u16 *)G2S_GetBG3ScrPtr();
                    int tile = k + offset + 0x2e1 + j * 24;
                    u32 col = k + x;
                    u32 y = self->row + j;
                    (map + (y << 5))[col] = tile | 0x4000;
                }
            }
        }
    }
}
