#include "../game/ov002_chain.h"

extern int Ov002_TributeSlot(Ov002Effect *effect, int player, int slot);

void Ov002_TributeOwnSlot(int a, int b) {
    Ov002Effect s = {0};
    s.player = a;
    Ov002_TributeSlot(&s, a, b);
}
