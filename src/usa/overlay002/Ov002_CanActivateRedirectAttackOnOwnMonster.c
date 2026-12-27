#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateRedirectAttackOnOwnMonster(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002CardWord *slot;
    int defendingPlayer;
    int defendingSlot;

    if (previous != 0 && previous->id == effect->id) {
        return 0;
    }
    if (effect->event != EVENT_ATTACK) {
        goto fail;
    }
    {
        int attackingPlayer = BATTLE.player;
        defendingPlayer = BATTLE.other;
        defendingSlot = BATTLE.otherSlot;
        if (attackingPlayer != (1 - effect->player)) {
            goto fail;
        }
        if (defendingPlayer != effect->player) {
            goto fail;
        }
    }
    if (defendingSlot > LAST_MONSTER_SLOT) {
        goto fail;
    }
    slot = (Ov002CardWord *)(((char *)&DUEL) + (defendingPlayer & 1) * (int)sizeof(Ov002Player) +
            defendingSlot *
            (int)sizeof(Ov002Slot) + 0x30);

    if (slot->id != 0) {
        return 1;
    }
fail:
    return 0;
}
