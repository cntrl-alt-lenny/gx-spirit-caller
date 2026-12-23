#include "ov004_wifi.h"

extern const u16 data_ov004_0220ad50[];

void func_ov004_021f109c(u8 *addr, int row)
{
    unsigned short text[0x10];

    func_020aeda4(text, 0x10, data_ov004_0220ad50, addr[0], addr[1], addr[2], addr[3]);
    func_ov004_021feec4(data_ov004_02293bd4->canvas, 0x5f, row * 0x1d + 8, 2, 7, text, 1);
}
