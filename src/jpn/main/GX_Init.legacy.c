#include <nitro/mi.h>
#include <nitro/os_lock.h>

typedef unsigned short u16;
extern void GX_InitGXState(void);
extern void OS_HaltForever(void);
extern void MI_DmaFill32(unsigned int dmaNo, void *src, unsigned int value, unsigned int size);
extern u16 gGxVramLockId;
extern int gGxDmaChannel;

void GX_Init(void) {
    int result;

    *(volatile u16 *)0x04000304 |= 0x8000;
    *(volatile u16 *)0x04000304 = (*(volatile u16 *)0x04000304 & 0xfffffdf1) | 0x20e;
    *(volatile u16 *)0x04000304 |= 1;
    GX_InitGXState();
    while (gGxVramLockId == 0) {
        result = OS_GetLockID();
        if (result == -3) {
            OS_HaltForever();
        }
        gGxVramLockId = result;
    }
    *(volatile u16 *)0x04000004 = 0;
    *(volatile unsigned int *)0x04000000 = 0;
    if (gGxDmaChannel != -1) {
        MI_DmaFill32(gGxDmaChannel, (void *)0x04000008, 0, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MI_DmaFill32(gGxDmaChannel, (void *)0x04001000, 0, 0x70);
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
