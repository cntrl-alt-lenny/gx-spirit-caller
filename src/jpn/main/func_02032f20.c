#include <nitro/os_irq.h>

/* Set the word at 0xebc with interrupts off. One of eight such setters from func_02032f20 on. */
void func_02032f20(void *obj, int value) {
    int saved = OS_DisableIrq();

    *(int *)((char *)obj + 0xebc) = value;
    OS_RestoreIrq(saved);
}
