#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

int Ov002_CountMonstersInDeck(int player) {
    u32 i = 0;
    int count = 0;

    if (i < gOv002_Duel.players[player & 1].deckCount) {
        do {
            if (Card_IsMonster(gOv002_Duel.players[player & 1].deck[i].id) != 0) {
                count++;
            }
            i++;
        } while (i < gOv002_Duel.players[player & 1].deckCount);
    }
    return count;
}
