#include <nitro/os_irq.h>

extern void WaitByLoop(int count);
extern int OS_ReadOwnerOfLockWord(int addr);
extern int OS_TryLockCartridge(void *lockId);

typedef struct {
    int field_0;
    int field_4;
} A1_t;

void func_020a5d9c(void *a0, A1_t *a1) {
    for (;;) {
        a1->field_4 = OS_DisableIrq();
        a1->field_0 = OS_ReadOwnerOfLockWord(0x027fffe8) & 0x40;
        if (a1->field_0 != 0) {
            return;
        }
        if (OS_TryLockCartridge(a0) == 0) {
            return;
        }
        OS_RestoreIrq(a1->field_4);
        WaitByLoop(1);
    }
}
