#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int Ov002_CountSpellsInGraveByIcon(int player, int icon) {
    u32 i;
    u32 count = 0;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        u32 id = DUEL.players[player & 1].grave[i].id;

        if (Card_GetType(id) == CARD_TYPE_SPELL && Card_GetIcon(id) == icon) {
            count++;
        }
    }
    return count;
}
