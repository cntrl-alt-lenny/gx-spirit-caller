#include "../game/ov002_chain.h"

int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test) {
    return Ov002_CountSlotsWhereExcept(effect, test, -1);
}
