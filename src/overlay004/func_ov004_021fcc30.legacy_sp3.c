#include "ov004_wifi.h"

typedef void (*PrintFunc)(int level, const char *fmt, const char *name);

extern const char *data_ov004_0220b280[];
extern const char data_ov004_0220b4a0[];
extern const char data_ov004_0220b4a8[];

void func_ov004_021fcc30(int state) {
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b4a0, data_ov004_0220b280[data_ov004_02293c68->state]);
    }
    data_ov004_02293c68->state = state;
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b4a8, data_ov004_0220b280[data_ov004_02293c68->state]);
    }
}
