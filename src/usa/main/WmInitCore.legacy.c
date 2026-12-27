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

extern u16 data_021a8c48;
extern Ctx *data_021a8c4c;
extern u8 data_021a8c50[];
extern u8 data_021a8c70[];
extern u16 data_021a8ce0[];
extern void MI_DmaFill32(u32 dmaNo, void *src, int value, u32 size);
extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern void WmClearFifoRecvFlag(void);
extern void WmReceiveFifo(int unused, void *msg, int flag);

int WmInitCore(u8 *buf, u32 mode, u32 size) {
    u32 irq;
    int i;
    int j;
    u16 *p;

    irq = OS_DisableIrq();
    if (data_021a8c48 != 0) {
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
    data_021a8c4c = (Ctx *)buf;
    data_021a8c4c->p0 = (u32)buf + 0x200;
    data_021a8c4c->p4 = data_021a8c4c->p0 + 0x300;
    data_021a8c4c->pC = data_021a8c4c->p4 + 0x800;
    data_021a8c4c->p10 = data_021a8c4c->pC + 0x100;
    WmClearFifoRecvFlag();
    data_021a8c4c->f14 = mode;
    data_021a8c4c->f14C = 0;
    data_021a8c4c->f150 = 0;
    for (i = 0; i < 16; i++) {
        data_021a8c4c->tabCC[i] = 0;
        data_021a8c4c->tab10C[i] = 0;
    }
    OS_InitMessageQueue(data_021a8c50, data_021a8c70, 10);
    for (p = data_021a8ce0, j = 0; j < 10; j++) {
        *p = 0x8000;
        DC_StoreRange(p, 2);
        OS_SendMessage(data_021a8c50, p, 1);
        p += 0x80;
    }
    PXI_SetFifoRecvCallback(10, WmReceiveFifo);
    data_021a8c48 = 1;
    OS_RestoreIrq(irq);
    return 0;
}
