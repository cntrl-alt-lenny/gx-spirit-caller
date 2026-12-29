#include "../game/os_state.h"
#include "../game/irq_control.h"

extern void OS_HaltForever(void);

void OSi_CommonCallback(int a, unsigned int b) {
    if ((((b & 0x7f00) << 8) >> 16) == 0x10) {
        gOsiResetReady = 1;
        return;
    }
    OS_HaltForever();
}
