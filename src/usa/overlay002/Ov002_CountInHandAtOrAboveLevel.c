#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetLevel(int id);

int Ov002_CountInHandAtOrAboveLevel(int player, int level) {
    u32 i;
    int count;

    for (count = i = 0; i < DUEL.players[player & 1].handCount; i++) {
        if ((int)Card_GetLevel(DUEL.players[player & 1].hand[i].id) >= level) {
            count++;
        }
    }
    return count;
}
