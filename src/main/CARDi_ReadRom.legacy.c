#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void CARD_CheckEnabled(void);
extern int CARDi_TryReadCardDma(void *out);
extern void CARD_WaitRomAsync(void *);
extern void CARDi_SetTask(int task);
extern void CARDi_ReadRomSyncCore(void *);

typedef struct {
    char p0[0x1c];
    int b, c, d, a;
    char p2c[0xc];
    int e, f;
    char p40[0xc4];
    int owner;
    char p108[4];
    char queue[8];
    int flags;
} Core;

extern Core gCartridgeState;
extern int gCartridgeRomOffset;
extern char gCardRomReader[];
extern int gOsThreadInfo[];

void CARDi_ReadRom(unsigned int a, int b, void *c, int d, void (*e)(void *), void *f, int g) {
    Core *const base = &gCartridgeState;
    void *request = gCardRomReader;
    int saved;
    int flags;

    CARD_CheckEnabled();
    saved = OS_DisableIrq();
    flags = base->flags;
    while (flags & 4) {
        OS_SleepThread(base->queue);
        flags = base->flags;
    }
    base->flags |= 4;
    base->e = (int)e;
    base->f = (int)f;
    OS_RestoreIrq(saved);
    base->a = a;
    base->b = b + gCartridgeRomOffset;
    base->c = (int)c;
    base->d = d;
    if (a <= 3) {
        MI_StopDma(a);
    }
    if (CARDi_TryReadCardDma(request)) {
        if (g) {
            return;
        }
        CARD_WaitRomAsync((void *)g);
        return;
    }
    if (g) {
        CARDi_SetTask((int)CARDi_ReadRomSyncCore);
        return;
    }
    base->owner = gOsThreadInfo[1];
    CARDi_ReadRomSyncCore(base);
}
