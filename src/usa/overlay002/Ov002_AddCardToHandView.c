#include "../game/ov002_board.h"

extern int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);

void Ov002_AddCardToHandView(Ov002HandView *hand, Ov002BoardCard *src) {
    Ov002BoardCard *dst;
    unsigned int *revealed;
    int visibleIndex, handIndex, wordIdx, bitPos;
    int count = hand->count + 1;

    hand->count = count;
    Ov002_ScrollHandToCard(hand, count - 1);
    visibleIndex = hand->count - 1 - hand->first;
    dst = &hand->cards[visibleIndex];
    revealed = hand->revealed;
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
    handIndex = hand->count - 1;
    wordIdx = handIndex / 32;
    bitPos = handIndex & 0x1f;
    revealed[wordIdx] &= ~(1u << bitPos);
}
