#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void func_02094688(const void *a, void *b, unsigned int c);

int func_02032ec4(char *self, void *a1) {
    OSIntrMode old = OS_DisableIrq();
    func_02094688(self + 0xe3c, a1, 64);
    OS_RestoreIrq(old);
    return 0;
}
