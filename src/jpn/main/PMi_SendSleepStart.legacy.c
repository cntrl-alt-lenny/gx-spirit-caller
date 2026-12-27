/* PMi_SendSleepStart: bail 1 if PMi_Lock() is 0. Otherwise clear
 * data_021a82f0, kick off PMi_SendPxiData(0x03006000), busy-wait on
 * data_021a82f0 becoming nonzero, clear both data_021a82f0 and
 * data_021a82f4, run PMi_SetLCDPower(0,2,0,0), then send two packed
 * command words built from a0/a1 via PMi_SendPxiData. */

#include <nitro/pm.h>

extern int PMi_SetLCDPower(int mode, int a1, int skip, int flag);

extern volatile int data_021a82f0;
extern volatile int data_021a82f4;

int PMi_SendSleepStart(int a0, int a1) {
    if (PMi_Lock() == 0) {
        return 1;
    }

    data_021a82f0 = 0;
    PMi_SendPxiData(0x03006000);

    while (data_021a82f0 == 0) {
    }
    data_021a82f0 = 0;
    data_021a82f4 = 0;
    PMi_SetLCDPower(0, 2, 0, 0);

    PMi_SendPxiData((a0 & 0xff) | 0x02006100);
    PMi_SendPxiData((a1 & 0xffff) | 0x01010000);
    return 0;
}
