#include "../game/ov002_field.h"

extern u32 Card_GetAttribute(int id);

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
