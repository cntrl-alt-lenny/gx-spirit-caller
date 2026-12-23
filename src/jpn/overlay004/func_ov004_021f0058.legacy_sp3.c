#include "ov004_wifi.h"

typedef struct {
    u8 key[4];
} TimerKeys;

extern TimerKeys data_ov004_02209384;

void func_ov004_021f0058(void) {
    TimerKeys keys = data_ov004_02209384;
    int i;

    for (i = 0; i < 4; i++) {
        if (data_ov004_02293964 == keys.key[i]) {
            data_ov004_02293974->litTimers[i] = 0x14;
            if (i & 1) {
                data_ov004_02293974->litTimers[i - 1] = 0;
                return;
            } else {
                data_ov004_02293974->litTimers[i + 1] = 0;
                return;
            }
        }
    }
}
