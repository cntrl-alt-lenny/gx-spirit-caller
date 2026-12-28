#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

void Ov002_ListCardsForNamedDeckSummon(int player, int effectId, int unusedFilter) {
    unsigned i;
    int target;
    Ov002CardWord *p;

    switch (effectId) {
    case MAGICAL_LABYRINTH:
        target = WALL_SHADOW;
        break;
    case DARK_MAGIC_CURTAIN:
        target = DARK_MAGICIAN;
        break;
    }
    i = 0;
    if (DUEL.players[player & 1].deckCount <= i) {
        return;
    }
    p = DUEL.players[player & 1].deck;
    do {
        int id = p->id;
        if (Card_HasSameName(id, target) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
        p++;
    } while (i < DUEL.players[player & 1].deckCount);
}
