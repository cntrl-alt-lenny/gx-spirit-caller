#include "../game/ov002_field.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

int Ov002_CountMonstersInHand(int player) {
    u32 i = 0;
    int count = 0;
    Ov002CardWord *card;
    Ov002Player *state;

    if (i < DUEL.players[player & 1].handCount) {
        state = &DUEL.players[player & 1];
        card = state->hand;
        do {
            if (Card_IsMonster(card->id) != 0) {
                count++;
            }
            i++;
            card++;
        } while (i < state->handCount);
    }
    return count;
}
