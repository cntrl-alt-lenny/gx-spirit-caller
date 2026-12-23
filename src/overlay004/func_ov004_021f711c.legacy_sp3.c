#include "ov004_wifi.h"

extern void func_ov004_021f70ec(void *task, void *arg);

void func_ov004_021f711c(const void *palette) {
    data_ov004_02293c20.src = palette;
    func_ov004_02200b60(1, func_ov004_021f70ec, 0, 0x78);
}
