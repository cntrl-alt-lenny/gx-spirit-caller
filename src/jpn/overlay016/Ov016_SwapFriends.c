#include "../game/ov016_core.h"

void Ov016_SwapFriends(Friend *a, Friend *b) {
    Friend swap;

    func_02094688(b, &swap, sizeof(Friend));
    func_02094688(a, b, sizeof(Friend));
    func_02094688(&swap, a, sizeof(Friend));
}
