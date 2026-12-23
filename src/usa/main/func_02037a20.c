#include <nitro/os_sync.h>

extern int data_0219b3b0;
extern int func_02037a74(void);
extern int func_0203c38c(void);

int func_02037a20(int lock) {
    int r;

    if (lock != 0) {
        OS_WakeupThreadDirect(&data_0219b3b0);
    }
    r = func_02037a74();
    if (r != 0) {
        if (r & 1) {
            return 1;
        }
        if ((unsigned int)func_0203c38c() >= 3) {
            return 1;
        }
    }
    return 0;
}
