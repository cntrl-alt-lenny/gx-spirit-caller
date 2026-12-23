#include "ov004_wifi.h"

void func_ov004_021fcc10(int value) {
    WirelessContext *s = data_ov004_02293c68;
    if ((unsigned int)(s->state - 9) > 1) {
        s->unk_54 = value;
    }
}
