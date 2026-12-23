#include "ov004_wifi.h"

extern int TP_GetUserInfo(unsigned short *out);
extern void TP_SetCalibrateParam(short *p);
extern void TP_RequestAutoSamplingStartAsync(u32 a, u32 b, void *entries, u32 n);
extern void TP_WaitBusy(int mask);
extern u32 TP_CheckError(u32 arg);

void func_ov004_02200090(void)
{
    unsigned short buf[6];

    data_ov004_02293c94 = func_ov004_021ff97c(0x3a, 4);
    if (TP_GetUserInfo(buf) == 0)
        func_02093bfc();
    TP_SetCalibrateParam((short *)buf);
    TP_RequestAutoSamplingStartAsync(0, 4, data_ov004_02293c94, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2) != 0)
        func_02093bfc();
    func_ov004_02200044();
}
