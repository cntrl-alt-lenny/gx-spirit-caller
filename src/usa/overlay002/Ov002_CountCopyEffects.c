#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountCopyEffects(int copy, int effectId) {
    return Ov002_CountEffectNodes(DUEL.records[copy].chain, effectId);
}
