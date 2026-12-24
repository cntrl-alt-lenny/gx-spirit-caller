#include <nitro/os_irq.h>

/* Set the word at 0xec8 with interrupts off. One of eight such setters from func_02032f20 on. */
void func_02032f58(void *obj, int value) {
    int saved = OS_DisableIrq();

    *(int *)((char *)obj + 0xec8) = value;
    OS_RestoreIrq(saved);
}
