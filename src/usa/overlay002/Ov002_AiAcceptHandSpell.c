#include "../game/ov002_ai.h"

extern u32 Card_GetType(int id);

int Ov002_AiAcceptHandSpell(int player, int area, int index) {
    Ov002CardWord *cards;

    if (area == HAND) {
        cards = DUEL.players[player & 1].hand;
        if (Card_GetType(cards[index].id) == CARD_TYPE_SPELL) {
            return 1;
        }
    }
    return 0;
}
