#include "ov004_wifi.h"

extern char data_ov004_0220ae54[];

extern void NNS_SndInit(void);
extern void NNS_SndArcInitOnMemory(void *p, char *base);
extern int NNS_SndArcPlayerSetup(int arg);
extern void func_02087de0(int *p);

void func_ov004_021f89dc(void)
{
    u32 size;

    data_ov004_022939d4 = func_ov004_021ff740(0x9c, 4);
    data_ov004_022939d4->data = func_ov004_021fdb14(data_ov004_0220ae54, &size, 0x20);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(data_ov004_022939d4, data_ov004_022939d4->data);
    NNS_SndArcPlayerSetup(0);
    func_02087de0((int *)&data_ov004_022939d4->handle);
    data_ov004_022939d4->task = func_ov004_02200900(0, func_ov004_021f8918, 0, 0xc8);
}
