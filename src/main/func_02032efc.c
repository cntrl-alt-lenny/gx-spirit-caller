#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void func_02094688(const void *a, void *b, unsigned int c);

int func_02032efc(char *self, int a1, const void *a2) {
    OSIntrMode old = OS_DisableIrq();
    func_02094688(a2, *(char **)(self + 0xe7c) + a1 * 12, 12);
    OS_RestoreIrq(old);
    return 0;
}
