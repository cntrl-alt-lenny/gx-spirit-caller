#include "ov004_wifi.h"
#include <nitro/math_crc.h>

extern int DWCi_BACKUPlWritePage(char *dst, int *flags, void *arg);

void Ov004_WriteSettingsPage(int index) {
    int flags[4];
    void *work;
    int i;
    u8 status = gOv004_Settings->pages[index].data.status;
    int mask = 1 << index;
    int active = 0;

    MI_CpuFill8(flags, 0, sizeof(flags));
    flags[index] = 1;
    if (index <= 2) {
        if (gOv004_Settings->pages[0].data.active & mask) {
            active = 1;
        }
        if (status == 0xff && active) {
            gOv004_Settings->pages[0].data.active &= ~mask;
            gOv004_Settings->pages[1].data.active &= ~mask;
            flags[0] = flags[1] = 1;
        } else if (status != 0xff && !active) {
            gOv004_Settings->pages[0].data.active |= mask;
            gOv004_Settings->pages[1].data.active |= mask;
            flags[0] = flags[1] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (flags[i]) {
            gOv004_Settings->pages[i].crc = MATH_CalcCRC16(gOv004_Settings->crcTable,
                                                           &gOv004_Settings->pages[i], 0xfe);
        }
    }

    work = Ov004_AllocMemory(0x100, 0x20);
    DWCi_BACKUPlWritePage((char *)gOv004_Settings, flags, work);
    Ov004_FreeAndClear(&work);
}
