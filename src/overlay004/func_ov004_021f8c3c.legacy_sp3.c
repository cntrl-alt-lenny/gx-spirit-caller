#include "ov004_wifi.h"

extern char data_ov004_0220b0b4[];

extern void NNS_SndInit(void);
extern void NNS_SndArcInitOnMemory(void *p, char *base);
extern int NNS_SndArcPlayerSetup(int arg);
extern void func_02087ec8(int *p);

void func_ov004_021f8c3c(void)
{
    u32 size;

    data_ov004_02293c34 = func_ov004_021ff9a0(0x9c, 4);
    data_ov004_02293c34->data = func_ov004_021fdd74(data_ov004_0220b0b4, &size, 0x20);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(data_ov004_02293c34, data_ov004_02293c34->data);
    NNS_SndArcPlayerSetup(0);
    func_02087ec8((int *)&data_ov004_02293c34->handle);
    data_ov004_02293c34->task = func_ov004_02200b60(0, func_ov004_021f8b78, 0, 0xc8);
}
