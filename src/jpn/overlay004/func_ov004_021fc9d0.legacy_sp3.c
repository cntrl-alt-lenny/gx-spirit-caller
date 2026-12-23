#include "ov004_wifi.h"

typedef void (*PrintFunc)(int level, const char *fmt, const char *name);

extern const char *data_ov004_0220b020[];
extern const char data_ov004_0220b240[];
extern const char data_ov004_0220b248[];

void func_ov004_021fc9d0(int state) {
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b240, data_ov004_0220b020[data_ov004_02293a08->state]);
    }
    data_ov004_02293a08->state = state;
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b248, data_ov004_0220b020[data_ov004_02293a08->state]);
    }
}
