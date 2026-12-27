#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);

void Ov002_ListCardsForNamedDeckSearch(int player, int effectId, int unusedFilter) {
    u32 i;
    u32 side;
    Ov002CardWord *e;

    switch (effectId) {
    case BERFOMET:
        effectId = GAZELLE_THE_KING_OF_MYTHICAL_BEASTS;
        break;
    case FUSION_SAGE:
        effectId = POLYMERIZATION;
        break;
    case BIRDFACE:
        effectId = HARPIE_LADY;
        break;
    case GREEN_GADGET:
        effectId = RED_GADGET;
        break;
    case RED_GADGET:
        effectId = YELLOW_GADGET;
        break;
    case YELLOW_GADGET:
        effectId = GREEN_GADGET;
        break;
    case 0x189f:
        effectId = 0x18a3;
        break;
    }
    i = 0;
    side = player & 1;
    if (i >= DUEL.players[side].deckCount) {
        return;
    }
    e = DUEL.players[side].deck;
    do {
        if (Card_HasSameName(e->id, effectId) != 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
        e++;
    } while (i < DUEL.players[side].deckCount);
}
