#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveLinkSelfToBattleSlot(Ov002Effect *effect, Ov002Effect *previous) {
    if ((DUEL.flags & 1)) {
        return 0;
    }
    if (!((DUEL.flags >> 1) & 1)) {
        return 0;
    }
    if (Ov002_RunCanActivateTest(effect, previous) != 2) {
        return 0;
    }
    if (DUEL.players[BATTLE.player & 1].slots[BATTLE.slot].card.id) {
        Ov002_TryAddSlotEffect(effect, BATTLE.player, BATTLE.slot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 8, 0);
    }
    return 0;
}
