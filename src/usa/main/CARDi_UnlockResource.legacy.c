/* CARDi_UnlockResource: release-side of a refcounted resource in
 * data_021a83e0 (see CARDi_LockResource.legacy.c for the acquire-side
 * sibling, and CARD_Init.legacy.c / CARDi_ReadFromCache.legacy.c for
 * other data_021a83e0 field usages). If the caller doesn't own the
 * resource (field_8 != a0) or the refcount is already 0, just runs
 * the notify helper. Otherwise notifies on an id mismatch, decrements
 * the refcount, and on reaching 0 marks the resource free (-3) and
 * clears field_18. Unconditionally zeroes *field_0 and restores irq. */

#include <nitro/os_irq.h>

typedef struct {
    int *field_0;
    char pad_4[4];
    int field_8;
    int field_c;
    char field_10[8];
    int field_18;
} Data_021a84c0_t;

extern Data_021a84c0_t data_021a83e0;
extern void func_02093b08(void);
extern void OS_WakeupThread(void *p, int v);

void CARDi_UnlockResource(int a0, int a1) {
    Data_021a84c0_t *p = &data_021a83e0;
    int saved = OS_DisableIrq();

    if (p->field_8 != a0 || p->field_c == 0) {
        func_02093b08();
    } else {
        if (p->field_18 != a1) {
            func_02093b08();
        }
        p->field_c -= 1;
        if (p->field_c == 0) {
            p->field_8 = ~2;
            p->field_18 = 0;
            OS_WakeupThread(&p->field_10, 0);
        }
    }

    *p->field_0 = 0;
    OS_RestoreIrq(saved);
}
