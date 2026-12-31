#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

extern u32 Card_GetIcon(int id);
void Ov002_ListCardsForGraveEquipsForWarriors(int player, int unused1, int unused2) {
    int flags[5];
    Ov002Effect m = {0};
    int i;
    int any = 0;
    int j;
    Ov002Player *pl;
    m.player = player;
    m.slot = 11;
    m.category = 0;
    pl = &gOv002_Duel.players[player & 1];
    for (i = 0; i <= 4; i++) {
        if (pl->slots[i].card.id && pl->slots[i].active && Ov002_GetSlotType(player, i) == 0xf) {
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
            Ov002CardWord *c = &pl->grave[i];
            int id = c->id;
            if (Card_GetIcon(id) == 3) {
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
