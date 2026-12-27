#include <nitro/os_irq.h>

extern char *data_021a9840;
extern int func_020a5784(void);
extern void func_020a55c8(void *node, int value, void *c, int priority);

void func_020a5574(void *p) {
    int saved = OS_DisableIrq();
    if (func_020a5784()) {
        func_020a55c8(data_021a9840 + 0xc4, 0, p, 0);
    }
    OS_RestoreIrq(saved);
}
