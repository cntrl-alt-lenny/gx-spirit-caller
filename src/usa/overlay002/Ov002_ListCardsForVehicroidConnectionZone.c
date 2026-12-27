#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsVehicroid(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanFuseFromHandOrField(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForVehicroidConnectionZone(int player, int unused1, int unused2) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
        p = data_ov002_022cf08c.players[player & 1].extra;
        do {
            int id = p->id;
            if (Card_IsVehicroid(id) != 0 &&
                func_ov002_021ca310(player, id) != 0 &&
                Ov002_CanFuseFromHandOrField(player, id) != 0)
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
    }
}
