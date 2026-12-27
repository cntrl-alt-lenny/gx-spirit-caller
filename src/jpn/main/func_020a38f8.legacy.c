/* Keep interrupts disabled until communication has ended. */

#include <nitro/os_irq.h>

typedef struct { char _pad[0x1000]; } region_t;
extern region_t *gMbWork;
extern void func_02093b08(void);
extern int MBi_CommEnd(void);

void func_020a38f8(void) {
    int saved = OS_DisableIrq();
    if (*(int *)((char *)gMbWork + 0x1000 + 0x320) == 0) {
        func_02093b08();
    }
    MBi_CommEnd();
    OS_RestoreIrq(saved);
}
