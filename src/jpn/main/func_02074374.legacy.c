#include <nitro/os_sync.h>

extern int data_0219ee10;
extern void func_02091680(void);

void func_02074374(void) {
    if (data_0219ee10 == 0) {
        OS_YieldThread();
    } else {
        func_02091680();
    }
}
