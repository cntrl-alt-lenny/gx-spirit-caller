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
    if (!DwcMatch_GetWork()) return 0;
    MI_CpuFill8(data_0219dbb4, 0, 0x20);
    for (i = 0; i <= DwcMatch_GetWork()->unke; i++) {
        if (!(((struct State *)DwcMatch_GetWork())->mask &
              (1 << DwcMatch_GetWork()->unk2c8[i]))) break;
        data_0219dbb4[i] = DwcMatch_GetWork()->unk2c8[i];
    }
    *out = data_0219dbb4;
    return DwcMatch_GetWork()->unke + 1;
}
