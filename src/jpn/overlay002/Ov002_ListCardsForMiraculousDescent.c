#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"
extern int Card_IsMonster(int id);
extern int Card_GetType(int id);
extern int func_ov002_021c3528(int a, int b, int c);
extern int func_ov002_021c97ac(int player, int area, int index);

void Ov002_ListCardsForMiraculousDescent(int player, int unused1, int unused2) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].removedCount) {
        p = data_ov002_022cf08c.players[player & 1].removed;
        do {
            int id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetType(id) == 17 &&
                func_ov002_021c3528(player, player, i) != 0 &&
                func_ov002_021c97ac(player, REMOVED, i) != 0)
                Ov002_AddToCardList(player, REMOVED, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].removedCount);
    }
}
