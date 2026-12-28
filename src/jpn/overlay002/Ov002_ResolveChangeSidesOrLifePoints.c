#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveChangeSidesOrLifePoints(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_STANDBY) {
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    Ov002_QueueRemoveSlotEffect(effect->player, effect->slot, effect->id, 1);
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 5, 1 - effect->player);
    Ov002_RequestChangeControl(effect->player, effect->slot);
    return 0;
}
