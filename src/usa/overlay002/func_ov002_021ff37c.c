#include "../game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);

int func_ov002_021ff37c(S021ff3bc *p, int unused1) {
    int xorbit = p->bit0 ^ p->bit14;
    unsigned int i;
    if (func_ov002_021ff2cc(p, unused1) == 0) return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[xorbit & 1].handCount) {
        do {
            if (Ov002_CountListableCards(xorbit, p->w0, i) != 0) return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[xorbit & 1].handCount);
    }
    return 0;
}
