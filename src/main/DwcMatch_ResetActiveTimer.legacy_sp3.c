#include <nitro/os_time.h>

typedef struct {
    unsigned char active;          /* +0x00 */
    unsigned char _b1;
    unsigned char b_02;            /* +0x02 */
    unsigned char _b3;
    int _f4;
    int f_08;                      /* +0x08 */
    int f_0c;                      /* +0x0c */
    unsigned long long start_tick; /* +0x10 */
    unsigned long long tick;       /* +0x18 */
} Timer;

extern Timer *gDwcMatchTimer;

void DwcMatch_ResetActiveTimer(int keep_start) {
    if (gDwcMatchTimer == 0) {
        return;
    }
    if (gDwcMatchTimer->active == 0) {
        return;
    }
    gDwcMatchTimer->f_08 = 0;
    gDwcMatchTimer->f_0c = 0;
    gDwcMatchTimer->b_02 = 0;
    gDwcMatchTimer->tick = OS_GetTick();
    if (keep_start != 0) {
        return;
    }
    gDwcMatchTimer->start_tick = OS_GetTick();
}
