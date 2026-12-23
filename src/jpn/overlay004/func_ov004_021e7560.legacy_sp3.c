#include "ov004_wifi.h"

extern AossParams *data_ov004_022938c8;
extern unsigned char data_ov004_022938c4;
extern unsigned char data_ov004_02209188[];

extern void func_02093a20(u8 *mac);
extern int func_ov004_021de4e0(void *(*alloc)(u32), void (*release)(void *ptr));

void func_ov004_021e7560(void) {
    AossUser user;

    data_ov004_022938c8 = func_ov004_021ff71c(sizeof(AossParams), 4);
    data_ov004_022938c4 = 0;
    MIi_CpuClear16(0, &user, sizeof(user));
    user.kind = 0x50;
    user.nameLength = 0xc;
    func_02094688(data_ov004_02209188, user.name, 0xc);
    data_ov004_022938c8->security = 3;
    data_ov004_022938c8->user = user;
    data_ov004_022938c8->scanCount = 1;
    data_ov004_022938c8->scanInterval = -1;
    data_ov004_022938c8->retryCount = 1;
    data_ov004_022938c8->retryInterval = -1;
    data_ov004_022938c8->timeout = -1;
    func_02093a20(data_ov004_022938c8->mac);
    if (func_ov004_021de4e0(func_ov004_021e7484, func_ov004_021e7478) != 0) {
        func_02093b08();
    }
}
