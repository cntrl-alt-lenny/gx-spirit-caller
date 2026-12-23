#include "ov004_wifi.h"

int func_ov004_021f1e04(void)
{
    int state;

    func_ov004_021f88a0();
    state = func_ov004_021f0974();
    if (state == 0xe) {
        return 0;
    }
    if (func_ov004_021f1144(state) == 0) {
        func_ov004_021f8988(9);
        return 1;
    }
    func_ov004_021f04f4(state);
    switch (state) {
    case 2:
    case 3:
    case 7:
    case 8:
        func_ov004_021f0058();
        break;
    }
    func_ov004_021f1c84(state);
    return 1;
}
