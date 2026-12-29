#include "../game/ov002_duel.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

void Ov002_ClearSlotAndEffects(void *p) {
    Ov002_ClearSlotEffectChain(p);
    Ov002_ClearDuelBytes(p, 0x14);
}
