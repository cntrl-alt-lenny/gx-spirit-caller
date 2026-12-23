#include "ov004_wifi.h"

extern void func_0209bf00(unsigned short lockId);
extern void func_0209bf20(unsigned short lockId);

int func_ov004_021fdc64(void *obj, int msg) {
    switch (msg) {
    case 9:
        func_0209bf20(data_ov004_02293a10->lockId);
        return 0;
    case 10:
        func_0209bf00(data_ov004_02293a10->lockId);
        return 0;
    case 1:
        return 4;
    }
    return 8;
}
