#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    int *field_0;
    int field_4;
    volatile int field_8;
    int field_c;
    int field_10[2];
    int field_18;
} Resource;
extern Resource gCartridgeState;
/* The IRQ primitive returns the saved mask in r0. */
extern void func_02093b08(void);

void CARDi_LockResource(int a0, int a1) {
    Resource *const p = &gCartridgeState;
    int saved = OS_DisableIrq();
    int owner = p->field_8;
    if (owner == a0) {
        if (p->field_18 != a1) {
            func_02093b08();
        }
    } else {
        if (p->field_8 != -3) {
            do {
                OS_SleepThread(p->field_10);
            } while (p->field_8 != -3);
        }
        p->field_8 = a0;
        p->field_18 = a1;
    }
    p->field_c++;
    *p->field_0 = 0;
    OS_RestoreIrq(saved);
}





