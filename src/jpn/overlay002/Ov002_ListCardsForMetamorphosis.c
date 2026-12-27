#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForMetamorphosis(int player, int unused, int typeArg)
{
    unsigned int type = typeArg;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].extraCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].extra;
    do {
        int id = slot->id;
        if (type == Card_GetLevel(id) && func_020307b4(id) != 0 && func_02030b30(id) != 0 && func_ov002_021ca310(player, id) != 0)
            Ov002_AddToCardList(player, EXTRA_DECK, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
}
