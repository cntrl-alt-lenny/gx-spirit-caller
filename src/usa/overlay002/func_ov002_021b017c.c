#include "ov002_core.h"

extern int Ov002_CountInHand(void *a, int b);

int func_ov002_021b017c(void *self) {
    if (Ov002_CountInHand(self, 0xfb7) == 0) return 0;
    if (Ov002_CountInHand(self, 0xfb8) == 0) return 0;
    if (Ov002_CountInHand(self, 0xfb9) == 0) return 0;
    if (Ov002_CountInHand(self, 0xfba) == 0) return 0;
    return Ov002_CountInHand(self, 0xfbb) != 0;
}
