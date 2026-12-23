/* OSi_DoUnlockByWord: validate a1->f_4 against a0, then disable-irq (variant
 * selected by a3), clear the handle, fire an optional callback, and
 * restore-irq (matching variant).
 */

#include <nitro/os_irq.h>

typedef struct {
    int f_0;
    unsigned short f_4;
} handle_t;

extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_RestoreInterrupts_IrqAndFiq(int saved);

int OSi_DoUnlockByWord(int a0, handle_t *a1, void (*a2)(void), int a3) {
    if (a0 != a1->f_4) {
        return -2;
    }
    int saved;
    if (a3 != 0) {
        saved = OS_DisableInterrupts_IrqAndFiq();
    } else {
        saved = OS_DisableIrq();
    }
    a1->f_4 = 0;
    if (a2 != 0) {
        a2();
    }
    a1->f_0 = 0;
    if (a3 != 0) {
        OS_RestoreInterrupts_IrqAndFiq(saved);
    } else {
        OS_RestoreIrq(saved);
    }
    return 0;
}
