#include "../game/ov002_battle.h"

extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToken(int id);

int Ov002_CanActivateBlastHeldByATribute(Ov002Effect *effect) {
    u32 id;

    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    if (BATTLE.player != 1 - effect->player) {
        return 0;
    }
    id = SLOT(BATTLE.player, BATTLE.slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(id) == 0 && Card_IsToken(id) == 0) {
        if (SLOT(BATTLE.player, BATTLE.slot).card.marked) {
            return 1;
        }
    }
    return 0;
}
