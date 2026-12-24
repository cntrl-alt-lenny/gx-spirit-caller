#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void *data_021a9840;

extern void func_020a5770(void *p);
extern void func_020a5828(void *ctx);

void func_020a57a0(char *a0, char *a1) {
    int saved;
    int aligned;

    saved = OS_DisableIrq();
    if (data_021a9840 == 0) {
        data_021a9840 = a0;
        func_020a5770(a0 + 0xc4);
        *(int *)(a0 + 0xc0) = 0;
        aligned = (int)(a1 - 0xe4) & ~3;
        OS_CreateThread(a0, func_020a5828, a0, a0 + 0xe4 + aligned, aligned, 0);
        OS_WakeupThreadDirect(a0);
    }
    OS_RestoreIrq(saved);
}
