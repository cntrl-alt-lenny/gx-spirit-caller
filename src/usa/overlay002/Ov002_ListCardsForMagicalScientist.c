#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForMagicalScientist(int player, int unused1, int unused2) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf08c.players[side].extraCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf08c.players[side].extra;
        do {
            int id = p->id;
            if ((int)Card_GetLevel(id) <= 6 && func_020307b4(id) && func_02030b30(id) && func_ov002_021ca310(player, id))
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[side].extraCount);
    }
}
