#include "../game/script_objects.h"

#include <nnsys/g2d.h>

extern int CellAnimation_IsPlaying(CellAnimation *sprite);
extern u16 CellAnimation_GetFrameCount(CellAnimation *sprite);

int Script_TickCellAnimations(ScriptSprite *sprite) {
    CellAnimation *cell;

    ScriptCellSet *set;
    unsigned short playbackFlags;
    unsigned short paused;
    int i;

    set = &sprite->animated.set;
    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
        if (i >= sprite->animated.data.animationCount) {
            continue;
        }
        if (!(set->mask & (1 << i))) {
            continue;
        }
        cell = set->cellAnimations[i];
        paused = set->paused[i];
        playbackFlags = set->playbackFlags[i];
        if (cell == 0) {
            continue;
        }
        if (paused != 0) {
            continue;
        }
        NNS_G2dTickCellAnimation(cell, 0x1000);
        if (CellAnimation_IsPlaying(cell) != 0) {
            continue;
        }
        if (playbackFlags & 1) {
            CellAnimation_SetFrame(cell, 0);
            CellAnimation_SetActive(cell, 1);
        } else {
            CellAnimation_SetFrame(cell, (unsigned short)(CellAnimation_GetFrameCount(cell) - 1));
        }
    }
    return 1;
}
