#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForApprenticeMagician(int player, int unused1, int unused2) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf08c.players[side].deckCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf08c.players[side].deck;
        do {
            int id = p->id;
            if (Card_IsMonster(id) && (int)Card_GetLevel(id) <= 2 && Card_GetType(id) == 0x12 && func_ov002_021ca360(player, id))
                Ov002_AddToCardList(player, DECK, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[side].deckCount);
    }
}
