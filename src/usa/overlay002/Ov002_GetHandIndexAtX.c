#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

struct Point { int x, y; };
extern int data_ov002_022cd65c[];
extern void Ov002_GetHandCardPosition(struct Point *out, Ov002HandView *hand, int index);

int Ov002_GetHandIndexAtX(Ov002HandView *hand, int x) {
    struct Point firstPosition, p;
    int first = hand->first;
    int offset, index;

    Ov002_GetHandCardPosition(&p, hand, first);
    firstPosition = p;
    if (hand->player == (data_ov002_022cd65c[1] ^ 1)) {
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
