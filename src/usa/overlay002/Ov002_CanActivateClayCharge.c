#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);

/* An attack must target the player's own Elemental Hero Clayman. */
int Ov002_CanActivateClayCharge(Ov002Effect *effect) {
    if (effect->event == EVENT_ATTACK && BATTLE.direct == 0 && BATTLE.other == effect->player) {
        if (Ov002_SlotMatchesCardId(BATTLE.other, BATTLE.otherSlot, ELEMENTAL_HERO_CLAYMAN) != 0) {
            return 1;
        }
    }
    return 0;
}
