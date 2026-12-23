#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef unsigned int u32;
typedef void (*FnPtr)(int);

struct D021a6710 {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
};
extern struct D021a6710 data_021a6630;

extern void MIi_CheckDma0SourceAddress(int a, int b, int c, int d);
extern int  OS_GetIrqFunction(int a);
extern void MIi_FIFOCallback(void);

#define HW_04000600 (*(volatile u32 *)0x04000600)

void MI_SendGXCommandAsync(int arg0, int arg1, int arg2, FnPtr arg3, int arg4) {
    if (arg2 == 0) {
        if (arg3 == 0) return;
        arg3(arg4);
        return;
    }

    while (((volatile struct D021a6710 *)&data_021a6630)->field_0 != 0) {
    }

    while (!((HW_04000600 & 0x7000000) >> 24 & 0x2)) {
    }

    {
        int saved;

        data_021a6630.field_10 = (int)arg3;
        data_021a6630.field_0 = 1;
        data_021a6630.field_4 = arg0;
        data_021a6630.field_8 = arg1;
        data_021a6630.field_c = arg2;
        data_021a6630.field_14 = arg4;

        MIi_CheckDma0SourceAddress(arg0, arg1, arg2, 0);
        MI_WaitDma(arg0);

        saved = OS_DisableIrq();
        {
            u32 v = HW_04000600;
            int hi = (int)((v & 0xc0000000u) >> 30);
            data_021a6630.field_18 = hi;
        }
        data_021a6630.field_1c = OS_GetIrqFunction(0x200000);
        HW_04000600 = (HW_04000600 & ~0xc0000000u) | 0x40000000;
        OS_SetIrqFunction(0x200000, MIi_FIFOCallback);
        OS_EnableIrqMask(0x200000);
        MIi_FIFOCallback();
        OS_RestoreIrq(saved);
    }
}
