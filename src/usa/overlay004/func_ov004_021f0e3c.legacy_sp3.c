#include "ov004_wifi.h"

extern const u16 data_ov004_0220aaf0[];

void func_ov004_021f0e3c(u8 *addr, int row)
{
    unsigned short text[0x10];

    func_020aecb0(text, 0x10, data_ov004_0220aaf0, addr[0], addr[1], addr[2], addr[3]);
    func_ov004_021fec64(data_ov004_02293974->canvas, 0x5f, row * 0x1d + 8, 2, 7, text, 1);
}
