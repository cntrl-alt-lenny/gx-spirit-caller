#include "../game/ov002_duel.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short unused : 15;
} halfword_bit0_t;

extern void func_ov002_021e2a4c(void);
extern void Ov002_SendDeckTopToGrave(int x, int one, int match);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveSimultaneousLoss(void *a) {
    halfword_bit0_t *h = (halfword_bit0_t *)((char *)a + 2);
    int i;
    func_ov002_021e2a4c();
    for (i = 0; i < 2; i++) {
        int x = data_ov002_022cf08c.turnPlayer ^ i;
        int match = (x == h->bit0) ? 0 : 1;
        Ov002_SendDeckTopToGrave(x, 1, match);
    }
    func_ov002_021e2b6c();
    return 0;
}
