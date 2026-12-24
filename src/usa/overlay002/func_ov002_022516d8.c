#include "../game/ov002_duel.h"

extern int Card_IsElementalHero(int id);
extern void Ov002_AddToCardList(int a, int b, int c);
void func_ov002_022516d8(int a, int unused1, int unused2) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            if (Card_IsElementalHero(p->id) != 0)
                Ov002_AddToCardList(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
