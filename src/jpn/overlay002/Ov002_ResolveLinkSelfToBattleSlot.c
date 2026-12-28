#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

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
