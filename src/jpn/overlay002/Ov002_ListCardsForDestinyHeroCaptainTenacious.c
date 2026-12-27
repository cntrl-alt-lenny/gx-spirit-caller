#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern u32 Ov002_FindCard(int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForDestinyHeroCaptainTenacious(int a, int b, int c) {
    u16 n = data_ov002_022cf08c.players[a & 1].slots[c].chain;
    while (n != 0) {
        Ov002Node *p = &data_ov002_022cf08c.nodes[n];
        n = p->next;
        if (p->kind < 6 && p->pair == b) {
            u32 v = Ov002_FindCard(p->value);
            if ((u8)((u16)v >> 8) == 14) {
                u8 player = v;
                u16 idx = v >> 16;
                if (func_ov002_021c3304(a, player, idx) != 0)
                    Ov002_AddToCardList(player, GRAVE, idx);
            }
        }
    }
}
