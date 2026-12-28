#include "../game/ov002_duel.h"

void Ov002_SetDuelFlag(int bit, int set) {
    if (set != 0) {
        gOv002_Duel.flags |= (1 << bit);
    } else {
        gOv002_Duel.flags &= ~(1 << bit);
    }
}
