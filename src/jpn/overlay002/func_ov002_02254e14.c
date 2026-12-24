#include "../game/ov002_duel.h"

extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021ba024(int a, int b, int c);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
void func_ov002_02254e14(int a, int b)
{
    int i, j, card;
    Ov002Slot *p;
    int v;
    Ov002CardWord *p2;
    Ov002Player *q;
    int n, k;
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id != 0x1368) return;
    card = data_ov002_022cf08c.players[a & 1].slots[b].counter;
    func_ov002_021d5a90(a, b, 0x1368, 1);
    for (i = 0; i < 2; i++) {
        p = data_ov002_022cf08c.players[i & 1].slots;
        for (j = 0; j <= 10; j++) {
            if (func_ov002_021ba024(i, j, card) != 0) {
                func_ov002_021d58dc(a, b, 0x1368, 3, (u16)(p->card.index * 2 + p->card.player));
            }
            p++;
        }
    }
    if (card != 0x12a1) return;
    for (k = 0; k < 2; k++) {
        q = &data_ov002_022cf08c.players[k & 1];
        n = 0;
        if (n < q->deckCount) {
        p2 = q->deck;
        do {
            v = p2->index * 2 + p2->player;
            if (func_ov002_021b3ef8(k, 11, 0x12a1, v) != 0) {
                func_ov002_021d58dc(a, b, 0x1368, 3, (u16)v);
            }
            n++;
            p2++;
        } while (n < q->deckCount);
        }
    }
}
