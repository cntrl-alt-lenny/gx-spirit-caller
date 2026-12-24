#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern void Ov002_AddToCardList(int a, int b, int c);

void func_ov002_0224bfd0(int arg0, int unused1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < data_ov002_022cf08c.players[arg0 & 1].deckCount) {
        p = data_ov002_022cf08c.players[arg0 & 1].deck;
        do {
            if (Ov002_SlotHasEffectValue(arg0, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                Ov002_AddToCardList(arg0, 13, i);
            }
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[arg0 & 1].deckCount);
    }
}
