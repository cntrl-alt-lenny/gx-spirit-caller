#include "ov004_wifi.h"

typedef void (*LoadFunc)(const void *src, unsigned long offset, unsigned long size);

extern const char data_ov004_0220a3e0[];
extern const char *data_ov004_0220a390[];

void func_ov004_021e3cc4(void) {
    data_ov004_022938b4 = func_ov004_021ff740(0xc0, 4);
    func_ov004_021e38fc(data_ov004_0220a3e0, func_0208f7d0);

    switch (func_ov004_021e76a4()) {
    case 0:
        func_ov004_021e38fc(data_ov004_0220a390[0], func_0208fb10);
        break;
    case 1:
        func_ov004_021e38fc(data_ov004_0220a390[1], func_0208fb10);
        break;
    }
}
