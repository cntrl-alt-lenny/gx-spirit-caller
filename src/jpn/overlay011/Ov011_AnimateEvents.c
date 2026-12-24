#include "../game/ov011_core.h"

/* One frame of the sign that all events share. */
void Ov011_AnimateEvents(void) {
    CellAnimation *sprite = data_ov011_021d3f20.work.eventSprites[0];

    if (CellAnimation_IsPlaying(sprite)) {
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}
