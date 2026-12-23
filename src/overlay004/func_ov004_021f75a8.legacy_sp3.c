#include "ov004_wifi.h"

void func_ov004_021f75a8(int index) {
    int diff;
    int volume;
    int pan;

    diff = data_ov004_02293c28->position - index;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff < 2) {
        volume = 0;
    } else if (diff >= 6) {
        volume = 0x7f;
    } else {
        volume = func_0208bde0(0x7f, 6 - diff);
    }
    func_ov004_021f8bc8(volume);
    if (diff < 2) {
        pan = -0x100;
    } else if (diff >= 6) {
        pan = 0x100;
    } else {
        pan = func_0208bde0(0x200, 6 - diff) - 0x100;
    }
    func_ov004_021f8ba4(0xffff, pan);
}
