#include "ov004_wifi.h"

extern AossParams *data_ov004_02293b28;
extern unsigned char data_ov004_02293b24;
extern unsigned char data_ov004_022093e8[];

extern void func_02093a20(u8 *mac);
extern int func_ov004_021de6f4(void *(*alloc)(u32), void (*release)(void *ptr));

void func_ov004_021e7774(void) {
    AossUser user;

    data_ov004_02293b28 = func_ov004_021ff97c(sizeof(AossParams), 4);
    data_ov004_02293b24 = 0;
    MIi_CpuClear16(0, &user, sizeof(user));
    user.kind = 0x50;
    user.nameLength = 0xc;
    func_02094688(data_ov004_022093e8, user.name, 0xc);
    data_ov004_02293b28->security = 3;
    data_ov004_02293b28->user = user;
    data_ov004_02293b28->scanCount = 1;
    data_ov004_02293b28->scanInterval = -1;
    data_ov004_02293b28->retryCount = 1;
    data_ov004_02293b28->retryInterval = -1;
    data_ov004_02293b28->timeout = -1;
    func_02093a20(data_ov004_02293b28->mac);
    if (func_ov004_021de6f4(func_ov004_021e7698, func_ov004_021e768c) != 0) {
        func_02093bfc();
    }
}
