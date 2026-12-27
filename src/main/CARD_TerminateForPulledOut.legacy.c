/* CARD_TerminateForPulledOut: checks bit 15 of the halfword at a fixed system
 * RAM address (0x027fffa8, top-of-RAM reset-parameter mirror). If
 * set, retries PM_ForceToPowerOff() via OS_SpinWait(0xa3a47) while it
 * keeps returning 4; if the final result is 0, skip the "ok" path.
 * When ok, calls func_0209d488(1,1). Always finishes with
 * func_02093bfc(). */

#include <nitro/os_time.h>

extern int PM_ForceToPowerOff(void);
extern void func_0209d488(int a0, int count);
extern void func_02093bfc(void);

void CARD_TerminateForPulledOut(void) {
    int ok = 1;

    if ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) {
        int r = PM_ForceToPowerOff();
        if (r == 4) {
            do {
                OS_SpinWait(0xa3a47);
                r = PM_ForceToPowerOff();
            } while (r == 4);
        }
        if (r == 0) {
            ok = 0;
        }
    }

    if (ok) {
        func_0209d488(1, 1);
    }
    func_02093bfc();
}
