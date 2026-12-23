#include "ov004_wifi.h"

extern int func_020a662c(void *table, void *data, int length);
extern int func_020443d4(char *dst, int *flags, void *arg);

void func_ov004_021f7dd4(int index) {
    int flags[4];
    void *work;
    int i;
    u8 status = data_ov004_022939d0->pages[index].data.status;
    int mask = 1 << index;
    int active = 0;

    func_02094500(flags, 0, sizeof(flags));
    flags[index] = 1;
    if (index <= 2) {
        if (data_ov004_022939d0->pages[0].data.active & mask) {
            active = 1;
        }
        if (status == 0xff && active) {
            data_ov004_022939d0->pages[0].data.active &= ~mask;
            data_ov004_022939d0->pages[1].data.active &= ~mask;
            flags[0] = flags[1] = 1;
        } else if (status != 0xff && !active) {
            data_ov004_022939d0->pages[0].data.active |= mask;
            data_ov004_022939d0->pages[1].data.active |= mask;
            flags[0] = flags[1] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (flags[i]) {
            data_ov004_022939d0->pages[i].crc = func_020a662c(
                data_ov004_022939d0->crcTable, &data_ov004_022939d0->pages[i], 0xfe);
        }
    }

    work = func_ov004_021ff740(0x100, 0x20);
    func_020443d4((char *)data_ov004_022939d0, flags, work);
    func_ov004_021ff6cc(&work);
}
