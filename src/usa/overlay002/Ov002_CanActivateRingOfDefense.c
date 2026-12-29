#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"

extern u32 Card_GetType(int id);

int Ov002_CanActivateRingOfDefense(Ov002Effect *effect, Ov002Effect *previous) {
    (void)effect;
    if (previous == 0) {
        return 0;
    }
    if (Card_GetType(previous->id) != CARD_TYPE_TRAP) {
        return 0;
    }
    return Ov002_GetEffectDamageSides(previous) != 0;
}
