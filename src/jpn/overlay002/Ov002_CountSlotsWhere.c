#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);

int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test) {
    return Ov002_CountSlotsWhereExcept(effect, test, -1);
}
