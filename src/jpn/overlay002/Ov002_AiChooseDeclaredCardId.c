#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_ShouldOpenHand(int player);
extern int Card_IsFusion(int id);

int Ov002_AiChooseDeclaredCardId(int player, int id) {
    int opponent;
    unsigned int index;
    Ov002CardWord *cards;

    switch (id) {
    case ARCHFIENDS_OATH: {
        index = Ov002_Random(DUEL.players[player & 1].deckCount);
        id = DUEL.players[player & 1].deck[index].id;
        break;
    }
    case DARK_DESIGNATOR:
        id = TRIBE_INFECTING_VIRUS;
        break;
    default:
        opponent = 1 - player;
        id = TRIBE_INFECTING_VIRUS;
        if (Ov002_ShouldOpenHand(opponent) && DUEL.players[opponent & 1].handCount) {
            index = Ov002_Random(DUEL.players[opponent & 1].handCount);
            id = DUEL.players[(u32)opponent & 1].hand[index].id;
        } else if (DUEL.players[opponent & 1].graveCount) {
            index = Ov002_Random(DUEL.players[opponent & 1].graveCount);
            cards = DUEL.players[(u32)opponent & 1].grave;
            if (!Card_IsFusion(cards[index].id)) {
                id = cards[index].id;
            }
        }
    }
    DUEL.dialogResult = id;
    return id;
}
