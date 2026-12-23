#include "ov004_wifi.h"

extern int func_0209e404(void);

int func_ov004_021fbed0(u16 channel) {
    int mask = func_0209e404();

    if (mask == 0x8000) {
        func_ov004_021fc9b0(3);
        func_ov004_021fc9d0(9);
        return 3;
    }
    if (mask == 0) {
        func_ov004_021fc9b0(0x16);
        func_ov004_021fc9d0(9);
        return 0x18;
    }
    while (!((1 << (channel - 1)) & mask)) {
        channel++;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return (unsigned short)func_ov004_021fbdcc(func_ov004_021fbdf4, channel);
}
