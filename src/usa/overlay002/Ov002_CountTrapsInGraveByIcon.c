#include "../game/ov002_field.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int Ov002_CountTrapsInGraveByIcon(int player, int icon) {
    u32 i;
    int count = 0;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        int id = DUEL.players[player & 1].grave[i].id;

        if (Card_GetType(id) == CARD_TYPE_TRAP) {
            if (Card_GetIcon(id) == icon) {
                count++;
            }
        }
    }
    return count;
}
