#include <nitro/mi.h>

extern void *DwcMatch_GetWork(void);
extern unsigned char data_0219dc94[];

struct State {
    unsigned char pad0[0xe];
    unsigned char count;
    unsigned char pad1[0x2c1];
    unsigned char entries[32];
    unsigned int mask;
};

int func_0204f8f0(unsigned char **out)
{
    int i;
    if (!DwcMatch_GetWork()) return 0;
    MI_CpuFill8(data_0219dc94, 0, 0x20);
    for (i = 0; i <= ((struct State *)DwcMatch_GetWork())->count; i++) {
        if (!(((struct State *)DwcMatch_GetWork())->mask &
              (1 << ((struct State *)DwcMatch_GetWork())->entries[i]))) break;
        data_0219dc94[i] = ((struct State *)DwcMatch_GetWork())->entries[i];
    }
    *out = data_0219dc94;
    return ((struct State *)DwcMatch_GetWork())->count + 1;
}
