#include <nitro/mi.h>
#include <nitro/os_lock.h>

typedef unsigned short u16;
extern void GX_InitGXState(void);
extern void func_02093b08(void);
extern void MI_DmaFill32(int channel, void *dst, int value, unsigned int size);
/* The assembly-only definition has no C parameters; its ABI takes three. */
extern u16 data_021a621c;
extern int data_021023bc;

void GX_Init(void)
{
    int result;
    *(volatile u16 *)0x04000304 |= 0x8000;
    *(volatile u16 *)0x04000304 = (*(volatile u16 *)0x04000304 & 0xfffffdf1) | 0x20e;
    *(volatile u16 *)0x04000304 |= 1;
    GX_InitGXState();
    while (data_021a621c == 0) {
        result = OS_GetLockID();
        if (result == -3) func_02093b08();
        data_021a621c = result;
    }
    *(volatile u16 *)0x04000004 = 0;
    *(volatile unsigned int *)0x04000000 = 0;
    if (data_021023bc != -1) {
        MI_DmaFill32(data_021023bc, (void *)0x04000008, 0, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MI_DmaFill32(data_021023bc, (void *)0x04001000, 0, 0x70);
    } else {
        Fill32(0, (void *)0x04000008, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        Fill32(0, (void *)0x04001000, 0x70);
    }
    *(volatile u16 *)0x04000020 = 0x100;
    *(volatile u16 *)0x04000026 = 0x100;
    *(volatile u16 *)0x04000030 = 0x100;
    *(volatile u16 *)0x04000036 = 0x100;
    *(volatile u16 *)0x04001020 = 0x100;
    *(volatile u16 *)0x04001026 = 0x100;
    *(volatile u16 *)0x04001030 = 0x100;
    *(volatile u16 *)0x04001036 = 0x100;
}
