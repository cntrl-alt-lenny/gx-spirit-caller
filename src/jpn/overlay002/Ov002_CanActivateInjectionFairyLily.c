#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* During damage calculation, if this slot attacks or is attacked and has no node of this card with value 0. */
int Ov002_CanActivateInjectionFairyLily(Ov002Effect *effect) {
    int player, slot;

    if (effect->event != EVENT_CALCULATE_DAMAGE) {
        return 0;
    }
    player = effect->player;
    slot = effect->slot;
    if (Ov002_SlotHasEffectValue(player, slot, effect->id, 0) != 0) {
        return 0;
    }
    if (BATTLE.player != effect->player || BATTLE.slot != effect->slot) {
        if (BATTLE.other != effect->player || BATTLE.otherSlot != effect->slot) {
            goto no;
        }
    }
    return 1;
no:
    return 0;
}
