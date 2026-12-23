#include "game/ov002_duel.h"

typedef struct {
    char pad[0x18];
    int field_18;
} data_022cd3f4_t;
extern data_022cd3f4_t data_ov002_022cd3f4;

extern void func_ov002_021d479c(unsigned short x, unsigned short y, int one1, int one2);

void func_ov002_0225a51c(int a, int b) {
    data_ov002_022cf16c.battleStep = 1;
    data_ov002_022cf16c.battleStepState = 0;
    if (data_ov002_022cd3f4.field_18 == 0) {
        return;
    }
    {
        int flag = (a != 0) ? 0x8000 : 0;
        unsigned short x = (unsigned short)(flag | 0x1b);
        unsigned short y = (unsigned short)b;
        func_ov002_021d479c(x, y, 1, 1);
    }
}
