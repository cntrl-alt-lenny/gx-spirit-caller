#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct Container {
    void *head;
    void *f04;
} Container;

typedef struct {
    char pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;

typedef struct {
    int *head;
    char pad04[0x18];
    unsigned int pos;
    unsigned int *dst;
    unsigned int remain;
    int dma;
    char pad2c[0xc];
    void (*callback)(void *);
    void *argument;
    char pad40[4];
    ctx_020919d8_t thread;
    char padac[0x60];
    Container queue;
    unsigned int flags;
} Core;

extern Core gCartridgeState;
extern unsigned int CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(unsigned int value);
extern void CARDi_SetCardDma(void);

void CARDi_OnReadCard(void) {
    MI_StopDma(gCartridgeState.dma);
    gCartridgeState.pos += 0x200;
    gCartridgeState.dst += 0x80;
    gCartridgeState.remain -= 0x200;
    if (gCartridgeState.remain == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        {
            Core *const core = &gCartridgeState;

            void (*callback)(void *);
            void *argument;
            int saved;

            CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
            *core->head = 0;
            callback = core->callback;
            argument = core->argument;
            saved = OS_DisableIrq();
            core->flags &= ~0x4c;
            OS_WakeupThread(&core->queue);
            if (core->flags & 0x10) {
                OS_WakeupThreadDirect(&core->thread);
            }
            OS_RestoreIrq(saved);
            if (callback) {
                callback(argument);
            }
        }
    } else {
        CARDi_SetCardDma();
    }
}
