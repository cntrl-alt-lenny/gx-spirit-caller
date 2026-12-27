#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void func_02094688(const void *a, void *b, unsigned int c);

int func_02032e8c(char *self, const void *a1) {
    OSIntrMode old = OS_DisableIrq();
    func_02094688(a1, self + 0xe3c, 64);
    OS_RestoreIrq(old);
    return 0;
}
