#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern void Ov002_ClearMonsterLinksToSlot(int sourcePlayer, int sourceSlot);

/* Clear Fairy Box links from both monster rows, even when the phase was skipped. */
int Ov002_ClearFairyBoxLinks(void) {
    int player;
    int slot;
    Ov002Slot *backRow;

    for (player = 0; player < 2; player++) {
        slot = FIRST_BACK_ROW;
        backRow = &DUEL.players[player & 1].slots[FIRST_BACK_ROW];
        do {
            if (backRow->card.id == FAIRY_BOX) {
                Ov002_ClearMonsterLinksToSlot(player, slot);
            }
            slot++;
            backRow++;
        } while (slot < FIELD_SLOT);
    }
    return 1;
}
