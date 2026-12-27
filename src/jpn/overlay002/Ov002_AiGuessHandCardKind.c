#include "../game/ov002_ai.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_ShouldOpenHand(int player);

/* For a hidden hand, only the first half (rounded up) contributes real card types. */
int Ov002_AiGuessHandCardKind(int player, int handIndex) {
    unsigned int i;
    int monsters = 0;
    int spells = 0;
    int id;
    int pick;
    Ov002CardWord *entry;
    Ov002Player *owner;

    if (Ov002_ShouldOpenHand(player)) {
        unsigned int kind = Card_GetType(DUEL.players[player & 1].hand[handIndex].id);
        if (kind == CARD_TYPE_SPELL) {
            return 1;
        }
        if (kind == CARD_TYPE_TRAP) {
            return 2;
        }
        return 0;
    }
    i = 0;
    if (DUEL.players[player & 1].handCount > i) {
        owner = &DUEL.players[player & 1];
        entry = owner->hand;
        do {
            if (i < (owner->handCount + 1) / 2) {
                id = entry->id;
                if (Card_IsMonster(id)) {
                    monsters++;
                } else if (Card_GetType(id) == CARD_TYPE_SPELL) {
                    spells++;
                }
            } else {
                if (Ov002_Random(2)) {
                    monsters++;
                } else {
                    spells++;
                }
            }
            i++;
            entry++;
        } while (i < owner->handCount);
    }
    pick = (int)Ov002_Random(DUEL.players[player & 1].handCount);
    return (pick >= monsters) + (pick >= monsters + spells);
}
