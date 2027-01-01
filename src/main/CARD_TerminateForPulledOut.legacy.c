/* The card was pulled out. With the lid closed it switches the console off, and tries again while the
 * answer is 4. With the lid open, or if that fails, it tells the other processor. Never returns. */

#include "game/card_service.h"
#include "game/power.h"
#include "game/shared_work.h"
#include <nitro/os_time.h>

extern void Cartridge_SendPxiWord(int a0, int count);
extern void OS_HaltForever(void);

void CARD_TerminateForPulledOut(void) {
    int stillOn = 1;

    if ((SHARED_KEYS & SHARED_KEYS_LID) >> 15) {
        int result = PM_ForceToPowerOff();
        if (result == 4) {
            do {
                OS_SpinWait(0xa3a47);
                result = PM_ForceToPowerOff();
            } while (result == 4);
        }
        if (result == 0) {
            stillOn = 0;
        }
    }

    if (stillOn) {
        Cartridge_SendPxiWord(1, 1);
    }
    OS_HaltForever();
}
