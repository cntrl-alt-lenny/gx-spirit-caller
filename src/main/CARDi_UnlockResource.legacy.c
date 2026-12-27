/* Release the resource when the last holder unlocks it. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    int *field_0;
    char pad_4[4];
    int field_8;
    int field_c;
    char field_10[8];
    int field_18;
} Data_021a84c0_t;

extern Data_021a84c0_t gCartridgeState;
extern void func_02093bfc(void);

void CARDi_UnlockResource(int lockId, int resource) {
    Data_021a84c0_t *p = &gCartridgeState;
    int saved = OS_DisableIrq();

    if (p->field_8 != lockId || p->field_c == 0) {
        func_02093bfc();
    } else {
        if (p->field_18 != resource) {
            func_02093bfc();
        }
        p->field_c -= 1;
        if (p->field_c == 0) {
            p->field_8 = ~2;
            p->field_18 = 0;
            OS_WakeupThread(&p->field_10);
        }
    }

    *p->field_0 = 0;
    OS_RestoreIrq(saved);
}
