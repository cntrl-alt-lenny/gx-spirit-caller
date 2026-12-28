#include "../game/ov002_buttons.h"
#include <nnsys/g2d.h>

extern int gSave[];
extern const int gOv002_PhaseBarHeights[];
extern unsigned char gOv002_BoardOamManager[];
typedef struct { unsigned int attr; unsigned short tile; unsigned short pad; } Sprite;

void Ov002_DrawPhaseBar(Ov002PhaseBar *bar) {
    Sprite sprite;
    int field;
    int x;
    int y;
    int i;
    int tile;

    sprite.attr = 0x80002000;
    sprite.tile = 0x1400;
    field = (unsigned)(gSave[1] << 27) >> 30;
    x = field % 2 ? 0xe7 : 0;
    y = field / 2 ? 0 : 0x10;
    for (i = 0; i < 6; i++) {
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        if (i == bar->touched) {
            sprite.tile = (sprite.tile & ~0x3ff) | 0x60;
        } else if (i == bar->phase) {
            sprite.tile = (sprite.tile & ~0x3ff) | 0x58;
        } else {
            sprite.tile = (sprite.tile & ~0x3ff) | ((0x1400 + i * 0x400) / 128);
        }
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        y += gOv002_PhaseBarHeights[i];
    }
}
