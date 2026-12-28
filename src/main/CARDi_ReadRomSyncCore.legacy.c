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
    char pad04[0x34];
    void (*callback)(void *);
    void *argument;
    char pad40[4];
    ctx_020919d8_t thread;
    char padac[0x60];
    Container queue;
    unsigned int flags;
} Core;

extern Core gCartridgeState;
extern char gCardRomReader[];
extern int CARDi_ReadFromCache(char *request);
extern unsigned int CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(unsigned int value);

void CARDi_ReadRomSyncCore(int unused0) {
    char *request = gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        (*(void (**)(char *)) request)(request);
    }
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
}
