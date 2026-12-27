#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_RunCanActivateTest(void *effect, int context);
extern int func_ov002_021d5918(Ov002Effect *, int, int, u16, u16, u16);

int func_ov002_02224b28(Ov002Effect *effect, int previous) {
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
        func_ov002_021d5918(effect, BATTLE.player, BATTLE.slot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 8, 0);
    }
    return 0;
}
