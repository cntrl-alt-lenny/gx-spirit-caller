#include <nitro/os_sync.h>

typedef struct {
    char _pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;

typedef struct {
    char pad_0[0x104];
    ctx_020919d8_t *field_104;
    char pad_108[0xc];
    unsigned int field_114;
} Data_021a84c0_t;

extern Data_021a84c0_t gCartridgeState;

void CARDi_OnFifoRecv(int a, int b, int c) {
    if (a != 11) {
        return;
    }
    if (c == 0) {
        return;
    }
    *(unsigned int *)((char *)&gCartridgeState + 0x114) &= ~0x20;
    OS_WakeupThreadDirect(gCartridgeState.field_104);
}
