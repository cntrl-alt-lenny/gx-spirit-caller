#include "../game/ov002_field.h"
#include "../game/card_data.h"
#include "../game/ov002_card_search.h"

int Ov002_CountInGraveByAttribute(int player, int attribute) {
    u32 i;
    int count = 0;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (attribute == Card_GetAttribute(DUEL.players[player & 1].grave[i].id)) {
            count++;
        }
    }
    return count;
}
