#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef struct { u32 attr; unsigned short tile, pad; } Sprite;
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } gSave;
extern unsigned char gOv002_BoardOamManager[];

void Ov002_DrawOpponentWaitIcon(Ov002BoardMarkers *self) {
    Sprite sprite;
    int frame, y, x, tile, mode;

    frame = self->opponentWait;
    if (frame <= 30) {
        return;
    }
    tile = (0xc980 + ((frame / 32 % 4) << 10)) / 128;
    mode = (int)gSave.mode;
    y = (mode / 2 == 0) * 16;
    x = 224 - (mode % 2 ? 24 : 0);
    sprite.attr = ((x & 511) << 16) | ((y & 255) | 0x2000 | 0x80000000);
    sprite.tile = tile | 0x3000;
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
}
