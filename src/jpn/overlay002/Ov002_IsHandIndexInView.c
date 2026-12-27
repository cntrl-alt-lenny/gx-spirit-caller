#include "../game/ov002_board.h"

int Ov002_IsHandIndexInView(Ov002HandView *hand, int index) {
    int first = hand->first;

    if (index < first) {
        return 0;
    }
    return index < first + HAND_WINDOW;
}
