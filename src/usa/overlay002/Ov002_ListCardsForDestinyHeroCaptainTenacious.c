#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForDestinyHeroCaptainTenacious(int a, int b, int c) {
    u16 n = gOv002_Duel.players[a & 1].slots[c].chain;
    while (n != 0) {
        Ov002Node *p = &gOv002_Duel.nodes[n];
        n = p->next;
        if (p->kind < 6 && p->pair == b) {
            u32 v = Ov002_FindCard(p->value);
            if ((u8)((u16)v >> 8) == 14) {
                u8 player = v;
                u16 idx = v >> 16;
                if (Ov002_CanSpecialSummonFromGrave(a, player, idx) != 0)
                    Ov002_AddToCardList(player, GRAVE, idx);
            }
        }
    }
}
