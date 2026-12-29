#include "game/ov002_position.h"
#include "../game/ov002_duel_info.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern void Ov002_GetHandCardPosition(Ov002Point *out, Ov002HandView *hand, int index);

int Ov002_GetHandIndexAtX(Ov002HandView *hand, int x) {
    Ov002Point firstPosition, p;
    int first = hand->first;
    int offset, index;

    Ov002_GetHandCardPosition(&p, hand, first);
    firstPosition = p;
    if (hand->player == (gOv002_DuelInfo.localPlayer ^ 1)) {
        offset = -(x - (firstPosition.x + 11));
        index = offset / 22;
    } else {
        offset = x - (firstPosition.x - 11);
        index = offset / 22;
    }
    if (index >= (hand->count > HAND_WINDOW ? HAND_WINDOW : hand->count)) {
        return hand->count - 1;
    }
    if (index < 0) {
        index = 0;
    }
    return first + index;
}
