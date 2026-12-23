#include <nitro/os_sync.h>

extern int data_0219eef0;
extern void func_02091768(void);

void func_0207445c(void) {
    if (data_0219eef0 == 0) {
        OS_YieldThread();
    } else {
        func_02091768();
    }
}
