#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanActivateSilentMagicianLV4(Ov002Effect *a, Ov002Effect *b) {
    Ov002Slot *e = gOv002_Duel.players[a->player & 1].slots;
    if (a->copy != e[a->slot].card.index * 2 + e[a->slot].card.player) {
        return 0;
    }
    if (a->event == 0x19) {
        return Ov002_GetSlotSpellCounterCount(a->player, a->slot) < 5;
    }
    if (Ov002_SlotHasCurrentTurnEffect(a->player, a->slot, 0x181a) == 0) {
        return 0;
    }
    if (Ov002_GetSlotSpellCounterCount(a->player, a->slot) < 5) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(a, b);
}
