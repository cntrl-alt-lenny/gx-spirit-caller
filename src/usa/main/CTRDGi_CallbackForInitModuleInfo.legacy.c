#include "../game/cartridge_slot.h"

extern void OS_HaltForever(void);

void CTRDGi_CallbackForInitModuleInfo(int unused, int x) {
    int masked = x & 0x3f;
    if (masked == 1) {
        gCtrdgInitState.infoIsReady = 1;
        return;
    }
    OS_HaltForever();
}
