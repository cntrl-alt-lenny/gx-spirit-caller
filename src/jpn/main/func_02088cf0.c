#include <nitro/os_sync.h>

extern int data_021a5124;
extern int data_021a5128;
extern char data_021a512c[];
extern char data_021a514c[];
extern char data_021a5260[];
extern void *gSndArcCurrent;

extern void func_02088538(void);

void func_02088cf0(int prio)
{
    if (data_021a5124 != 0) {
        return;
    }
    data_021a5128 = 0;
    OS_InitMessageQueue(data_021a512c, data_021a514c, 8);
    OS_CreateThread(data_021a5260, func_02088538, 0, &gSndArcCurrent, 0x400, prio);
    data_021a5124 = 1;
    OS_WakeupThreadDirect(data_021a5260);
}
