/* CARDi_TaskThread: never-returning dispatch loop on gCartridgeState.
 * Waits (via OS_SleepThread(0), spinning) until field_114 bit3 is
 * set, then calls the function pointer at field_40 with &data as
 * arg, forever. No epilogue in the target -- infinite loop, matches
 * a bare for(;;). */

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    char pad_0[0x40];
    void (*field_40)(void *self);
    int field_44;
    char pad_48[0x104 - 0x48];
    void *field_104;
    char pad_108[0x114 - 0x108];
    int field_114;
} Data_021a84c0_t;

extern Data_021a84c0_t gCartridgeState;

void CARDi_TaskThread(void) {
    Data_021a84c0_t *p = &gCartridgeState;

    for (;;) {
        int saved = OS_DisableIrq();

        if (!(p->field_114 & 8)) {
            do {
                p->field_104 = &p->field_44;
                OS_SleepThread(0);
            } while (!(p->field_114 & 8));
        }

        OS_RestoreIrq(saved);
        p->field_40(p);
    }
}
