#ifndef GAME_OV002_BOARD_COPY_H_
#define GAME_OV002_BOARD_COPY_H_

#include "ov002_board.h"

/* Whole-structure assignment produces block copies instead of the original field loads. */
static inline void CopyBoardCard(Ov002BoardCard *dst, const Ov002BoardCard *src) {
    dst->active = src->active;
    dst->extraRotation = src->extraRotation;
    dst->angle = src->angle;
    dst->flip = src->flip;
    dst->moveTicks = src->moveTicks;
    dst->x = src->x;
    dst->y = src->y;
    dst->location = src->location;
    dst->cardId = src->cardId;
    dst->flashTicks = src->flashTicks;
}

#endif /* GAME_OV002_BOARD_COPY_H_ */
