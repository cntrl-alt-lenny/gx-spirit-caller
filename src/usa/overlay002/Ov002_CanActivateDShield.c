#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsDestinyHero(int id);
extern char gOv002_Duel_BattlePosition[];

/* An attack on the player's own face-up Destiny Hero in Attack Position. */
int Ov002_CanActivateDShield(Ov002Effect *effect) {
    int player, slot, row;

    if (effect->event != EVENT_ATTACK) {
        goto no;
    }

    player = BATTLE.other;
    slot = BATTLE.otherSlot;
    if (player != effect->player || BATTLE.direct != 0) {
        goto no;
    }

    if (Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) == 0) {
        goto no;
    }

    row = PLAYER_OFFSET(player);
    if (*(u16 *)(gOv002_Duel_BattlePosition + row + SLOT_OFFSET(slot)) != 0) {
        goto no;
    }
    if (ACTIVE(row, slot) != 0) {
        return 1;
    }

no:
    return 0;
}
