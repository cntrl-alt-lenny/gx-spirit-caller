#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Card_IsElementalHero(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForOOversoul(int a, int unused1, int unused2) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].graveCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->grave;
        do {
            u32 id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_IsElementalHero(id) != 0 && func_ov002_021c3304(a, a, i) != 0)
                Ov002_AddToCardList(a, GRAVE, i);
            i++;
            p++;
        } while (i < base->graveCount);
    }
}
