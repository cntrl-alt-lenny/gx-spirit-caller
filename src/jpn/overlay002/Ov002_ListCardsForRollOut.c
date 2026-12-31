#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsUnion(int id);
void Ov002_ListCardsForRollOut(int player, int unused1, int unused2) {
    int flags[5];
    Ov002Effect m = {0};
    int i;
    int any = 0;
    int j;
    m.player = player;
    m.slot = 11;
    m.category = 0;
    for (i = 0; i <= 4; i++) {
        if (gOv002_Duel.players[player & 1].slots[i].card.id &&
            gOv002_Duel.players[player & 1].slots[i].active) {
            any = 1;
            flags[i] = 1;
        } else {
            flags[i] = 0;
        }
    }
    if (!any) {
        return;
    }
    i = 0;
    if (i < gOv002_Duel.players[player & 1].graveCount) {
        do {
            Ov002CardWord *c = &gOv002_Duel.players[player & 1].grave[i];
            int id = c->id;
            if (Card_IsUnion(id) != 0) {
                m.id = id;
                m.copy = c->index * 2 + c->player;
                for (j = 0; j <= 4; j++) {
                    if (flags[j] && Ov002_MeetsEquipRules(&m, player, j) == 1) {
                        Ov002_AddToCardList(player, GRAVE, i);
                        break;
                    }
                }
            }
            i++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
