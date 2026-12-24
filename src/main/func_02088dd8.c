#include <nitro/os_sync.h>

extern int data_021a5204;
extern int data_021a5208;
extern char data_021a520c[];
extern char data_021a522c[];
extern char data_021a5340[];
extern void *gSndArcCurrent;

extern void func_02088620(void);

void func_02088dd8(int prio)
{
    if (data_021a5204 != 0) {
        return;
    }
    data_021a5208 = 0;
    OS_InitMessageQueue(data_021a520c, data_021a522c, 8);
    OS_CreateThread(data_021a5340, func_02088620, 0, &gSndArcCurrent, 0x400, prio);
    data_021a5204 = 1;
    OS_WakeupThreadDirect(data_021a5340);
}
