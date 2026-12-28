#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetStandbyLifePointCost(int cardId);

/* In the opponent's turn only, and only if a card on the player's side, face up or not, has a
 * listed Standby Phase cost. Cards with flag 6 set are left out. */
int Ov002_AiRepliesWithSolomonsLawbook(Ov002Effect *effect) {
    int slot;

    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        int id = SLOT(effect->player, slot).card.id;

        if (id != 0) {
            if (((SLOT(effect->player, slot).flags >> 6) & 1) == 0) {
                if (Ov002_GetStandbyLifePointCost(id) > 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
