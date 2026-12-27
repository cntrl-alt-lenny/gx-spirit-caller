#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int func_02030808(int id);
extern int func_02030b84(int a0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForMetamorphosis(int player, int unused, int typeArg)
{
    unsigned int type = typeArg;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].extraCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].extra;
    do {
        int id = slot->id;
        if (type == Card_GetLevel(id) && func_02030808(id) != 0 && func_02030b84(id) != 0 && func_ov002_021ca3f0(player, id) != 0)
            Ov002_AddToCardList(player, EXTRA_DECK, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
}
