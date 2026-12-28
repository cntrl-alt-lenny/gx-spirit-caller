#include "../game/power.h"
#include <nitro/os_time.h>
#include <nitro/pm.h>

#define LCD_WAIT_CYCLES 0x996a00
#define UTILITY_POWER_OFF 0xe

extern int PM_GetLCDPower(void);
extern int PM_GetBackLight(int *p8, int *p4);
extern int Pm_SetBacklight(int screen, int state);
extern int PM_SendUtilityCommandAsync(unsigned int code, PowerCallback callback, int *out);

/* Asks for the console to be switched off. If the screens are off, they are switched on first,
 * after a try at turning their lights off. Returns 0 when the request was sent. */
int PM_ForceToPowerOffAsync(PowerCallback callback, int *out) {
    int light0, light1;

    OS_SpinWait(LCD_WAIT_CYCLES);
    if (PM_GetLCDPower() != 1) {
        PM_GetBackLight(&light0, &light1);
        if (light0 != 0) {
            Pm_SetBacklight(0, 0);
        }
        if (light1 != 0) {
            Pm_SetBacklight(1, 0);
        }
        while (PM_SetLCDPower(1) == 0) { /* refuses for some frames after they went off */
            OS_SpinWait(LCD_WAIT_CYCLES);
        }
    }
    return PM_SendUtilityCommandAsync(UTILITY_POWER_OFF, callback, out);
}
