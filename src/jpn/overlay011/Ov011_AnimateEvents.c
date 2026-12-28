#include "../game/ov011_core.h"

/* One frame of the sign that all events share. */
void Ov011_AnimateEvents(void) {
    CellAnimation *sprite = gOv011_MapScene.work.eventSprites[0];

    if (CellAnimation_IsPlaying(sprite)) {
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}
