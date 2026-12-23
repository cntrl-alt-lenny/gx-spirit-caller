#include "ov004_wifi.h"

/* defined with a void * parameter, but the value passed here is a halfword id */
extern void func_0209bff4(unsigned short lockId);
extern void func_0209c014(unsigned short lockId);

int func_ov004_021fdec4(void *obj, int msg) {
    switch (msg) {
    case 9:
        func_0209c014(data_ov004_02293c70->lockId);
        return 0;
    case 10:
        func_0209bff4(data_ov004_02293c70->lockId);
        return 0;
    case 1:
        return 4;
    }
    return 8;
}
