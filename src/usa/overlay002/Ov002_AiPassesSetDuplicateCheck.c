#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId);

int Ov002_AiPassesSetDuplicateCheck(int player, int id) {
    int i;
    Ov002Slot *entry;

    if (Card_GetIcon(id) == 2) {
        return id != DUEL.players[player & 1].slots[FIELD_SLOT].card.id;
    }
    if (Card_GetIcon(id) == 4) {
        if (Card_GetType(id) == CARD_TYPE_TRAP) {
            if (Ov002_AiHasCardInDeckHandGraveOrField(player, URIA_LORD_OF_SEARING_FLAMES)) {
                return 1;
            }
        } else {
            if (Ov002_AiHasCardInDeckHandGraveOrField(player, HAMON_LORD_OF_STRIKING_THUNDER)) {
                return 1;
            }
        }
    }
    entry = &DUEL.players[player & 1].slots[5];
    for (i = 5; i < 10; i++, entry++) {
        if (id == entry->card.id) {
            return 0;
        }
    }
    return 1;
}
