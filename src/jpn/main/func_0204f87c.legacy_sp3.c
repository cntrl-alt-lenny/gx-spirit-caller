#include "../game/match_record.h"

extern void MI_CpuFill8(void *, int, unsigned int);
extern unsigned char data_0219dbb4[];

struct State {
    unsigned char pad0[0xe];
    unsigned char count;
    unsigned char pad1[0x2b9];
    unsigned char entries[32];
    unsigned int mask;
};

int func_0204f87c(unsigned char **out)
{
    int i;
    if (!func_0204987c()) return 0;
    MI_CpuFill8(data_0219dbb4, 0, 0x20);
    for (i = 0; i <= func_0204987c()->unke; i++) {
        if (!(((struct State *)func_0204987c())->mask &
              (1 << func_0204987c()->unk2c8[i]))) break;
        data_0219dbb4[i] = func_0204987c()->unk2c8[i];
    }
    *out = data_0219dbb4;
    return func_0204987c()->unke + 1;
}
