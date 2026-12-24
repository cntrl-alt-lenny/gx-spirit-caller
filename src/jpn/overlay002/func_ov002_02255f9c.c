#include "ov002_core.h"

extern int func_ov002_021b3d48(int a, int b, int c);
extern void Ov002_QueueShowCardEffect(int a, int b);
extern int Ov002_DrawCards(int a, int b);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);

int func_ov002_02255f9c(void) {
    int i;
    for (i = 0; i < 2; i++) {
        int v = D016C->f_cec ^ i;
        if (func_ov002_021b3d48(v, 11, 0x1a0b)) {
            Ov002_QueueShowCardEffect(v, 0x1a0b);
            Ov002_DrawCards(v, 1);
            Ov002_QueueRemoveSlotEffect(v, 11, 11 + 0x1a00, 0);
            return 1;
        }
    }
    return 0;
}
