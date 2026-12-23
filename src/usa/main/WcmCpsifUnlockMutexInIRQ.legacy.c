#include <nitro/os_sync.h>

typedef struct {
    char pad_00[0x8];
    void *field_8;
    int field_c;
} Obj_0207c934;

extern void OS_IrqHandler(void);

void WcmCpsifUnlockMutexInIRQ(Obj_0207c934 *a0) {
    if (a0->field_8 != (void *)OS_IrqHandler) {
        return;
    }
    a0->field_c = a0->field_c - 1;
    if (a0->field_c != 0) {
        return;
    }
    a0->field_8 = 0;
    OS_WakeupThread(a0);
}
