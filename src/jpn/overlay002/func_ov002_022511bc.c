#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetAttackOrUnknown(int unused0);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_022511bc(int a, int b, int unused2) {
    int player = a & 1;
    u32 i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            id = p->id;
            if (Card_GetType(id) == Card_GetType(b) && Card_GetAttackOrUnknown(id) <= 0x5dc) {
                if (Ov002_SlotHasEffectValue(a, 11, 0x12a1, p->index * 2 + p->player) == 0)
                    Ov002_AddToCardList(a, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
