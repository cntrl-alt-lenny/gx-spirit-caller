#include "../game/touch.h"
#include <nitro/os_sync.h>

#include "../game/scene2d.h"

extern unsigned int Touch_IsPressed(void);
extern void ErrorScreen_Show(int error);
/* Reports error 5, then waits for a touch or for button bit 0. */
int ErrorScreen_ShowDamagedSave(void) {
    ErrorScreen_Show(5);
    for (;;) {
        Keys_Update();
        Touch_Update();
        if (Touch_IsPressed() != 0 || (gKeys.pressed & KEY_A)) {
            break;
        }
        OS_SleepThread(0);
    }
    return 1;
}
