#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetType(int id);

int Ov002_CountRemovedByType(u32 player, u32 type) {
    u32 i;
    int count = 0;

    for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
        if (type == Card_GetType(DUEL.players[player & 1].removed[i].id)) {
            count++;
        }
    }
    return count;
}
