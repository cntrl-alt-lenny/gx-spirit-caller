#include "../game/ov002_status.h"
#include "../game/save.h"
#include "../game/ov002_oam.h"
#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;

void Ov002_DrawOpponentWaitIcon(Ov002BoardMarkers *self) {
    Ov002StatusSprite sprite;
    int frame, y, x, tile, mode;

    frame = self->opponentWait;
    if (frame <= 30) {
        return;
    }
    tile = (0xc980 + ((frame / 32 % 4) << 10)) / 128;
    mode = (int)gSave.duelLayout;
    y = (mode / 2 == 0) * 16;
    x = 224 - (mode % 2 ? 24 : 0);
    sprite.attr = ((x & 511) << 16) | ((y & 255) | 0x2000 | 0x80000000);
    sprite.tile = tile | 0x3000;
    NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
}
