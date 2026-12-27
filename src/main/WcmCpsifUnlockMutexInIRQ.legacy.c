#include <nitro/os_sync.h>

typedef struct {
    char pad_00[0x8];
    void *field_8;
    int field_c;
} Obj_0207c934;

extern void OS_IrqHandler(void);

void WcmCpsifUnlockMutexInIRQ(Obj_0207c934 *mutex) {
    if (mutex->field_8 != (void *)OS_IrqHandler) {
        return;
    }
    mutex->field_c = mutex->field_c - 1;
    if (mutex->field_c != 0) {
        return;
    }
    mutex->field_8 = 0;
    OS_WakeupThread(mutex);
}
