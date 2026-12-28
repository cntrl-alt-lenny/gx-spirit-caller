#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_ResolveGreed(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_ResolveLifePointChanges(effect, previous);
    Ov002_QueueRemoveSlotEffect(effect->player, effect->slot, effect->id, 1);
    return 0;
}
