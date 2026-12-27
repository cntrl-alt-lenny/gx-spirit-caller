/* PM_ForceToPowerOffAsync: kick off OS_SpinWait(0x996a00); if PM_GetLCDPower()
 * doesn't report 1, fetch 2 flags via PM_GetBackLight and fire
 * func_0209ae54 for each set flag, then spin re-kicking
 * OS_SpinWait(0x996a00) until PM_SetLCDPower(1) reports nonzero.
 * Always finishes with PM_SendUtilityCommandAsync(0xe, param0, param1). */
#include <nitro/os_time.h>
#include <nitro/pm.h>

extern int PM_GetLCDPower(void);
extern int PM_GetBackLight(int *out1, int *out2);
extern int func_0209ae54(int a, int b);
extern int PM_SendUtilityCommandAsync(int cmd, void *callback, void *c);

int PM_ForceToPowerOffAsync(void *param0, void *param1) {
    int local0, local1;

    OS_SpinWait(0x996a00);
    if (PM_GetLCDPower() != 1) {
        PM_GetBackLight(&local0, &local1);
        if (local0 != 0) {
            func_0209ae54(0, 0);
        }
        if (local1 != 0) {
            func_0209ae54(1, 0);
        }
        if (PM_SetLCDPower(1) == 0) {
            do {
                OS_SpinWait(0x996a00);
            } while (PM_SetLCDPower(1) == 0);
        }
    }
    return PM_SendUtilityCommandAsync(0xe, param0, param1);
}
