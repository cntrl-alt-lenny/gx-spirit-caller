#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Ctx {
    u32 p0;
    u32 p4;
    u32 p8;
    u32 pC;
    u32 p10;
    u16 f14;
    u8 pad16[0xb6];
    u32 tabCC[16];
    u32 tab10C[16];
    u32 f14C;
    u16 f150;
} Ctx;

extern u16 gWmInitialized;
extern Ctx *gWmSystemWork;
extern u8 gWmCommandBufferQueue[];
extern u8 gWmCommandBufferMessages[];
extern u16 gWmCommandBuffers[];
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void WmClearFifoRecvFlag(void);
typedef union WmEvent WmEvent;
extern void WmReceiveFifo(int tag, WmEvent *event, int flag);

int WmInitCore(u8 *buf, u32 mode, u32 size) {
    u32 irq;
    int i;
    int j;
    u16 *p;

    irq = OS_DisableIrq();
    if (gWmInitialized != 0) {
        OS_RestoreIrq(irq);
        return 3;
    }
    if (buf == 0) {
        OS_RestoreIrq(irq);
        return 6;
    }
    if (mode > 3) {
        OS_RestoreIrq(irq);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreIrq(irq);
        return 6;
    }
    PXI_Init();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        OS_RestoreIrq(irq);
        return 4;
    }
    DC_InvalidateRange(buf, size);
    MI_DmaFill32(mode, buf, 0, size);
    gWmSystemWork = (Ctx *)buf;
    gWmSystemWork->p0 = (u32)buf + 0x200;
    gWmSystemWork->p4 = gWmSystemWork->p0 + 0x300;
    gWmSystemWork->pC = gWmSystemWork->p4 + 0x800;
    gWmSystemWork->p10 = gWmSystemWork->pC + 0x100;
    WmClearFifoRecvFlag();
    gWmSystemWork->f14 = mode;
    gWmSystemWork->f14C = 0;
    gWmSystemWork->f150 = 0;
    for (i = 0; i < 16; i++) {
        gWmSystemWork->tabCC[i] = 0;
        gWmSystemWork->tab10C[i] = 0;
    }
    OS_InitMessageQueue(gWmCommandBufferQueue, gWmCommandBufferMessages, 10);
    for (p = gWmCommandBuffers, j = 0; j < 10; j++) {
        *p = 0x8000;
        DC_StoreRange(p, 2);
        OS_SendMessage(gWmCommandBufferQueue, p, 1);
        p += 0x80;
    }
    PXI_SetFifoRecvCallback(10, (void (*)(int, unsigned int, int))WmReceiveFifo);
    gWmInitialized = 1;
    OS_RestoreIrq(irq);
    return 0;
}
