#include <nitro/os_thread.h>

extern void func_02093a0c(void *p);
extern void func_02075684(void *a0, int a1);
extern void func_020926d0(char *self);
extern void func_02092660(OSMutex *mutex);
extern void func_02091680(int delay);

int func_02041dc8(char *self)
{
    if (*(int *)(self + 0x112c) == 1) {
        func_02093a0c(self + 0x19d0);
        func_02075684(self + 0x19d0, 0x20);
    }
    func_020926d0(self + 0x1bf4);
    if (*(int *)(self + 0x1c0c) == 1) {
        func_02092660((OSMutex *)(self + 0x1bf4));
        return 0;
    }
    func_02092660((OSMutex *)(self + 0x1bf4));
    func_02091680(0xa);
    return 1;
}


