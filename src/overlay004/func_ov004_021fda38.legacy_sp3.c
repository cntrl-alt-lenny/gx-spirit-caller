#include "ov004_wifi.h"

extern u16 func_0209e124(void);

void func_ov004_021fda38(void) {
    func_ov004_021fc2d4(data_ov004_02293c6c->game.ggid);
    data_ov004_02293c6c->state = 1;
    data_ov004_02293c6c->tgid = func_0209e124();
    func_02094688(data_ov004_02293c6c->packets, data_ov004_02293c6c->myInfo, 0x40);
    data_ov004_02293c6c->connected = 0;
    data_ov004_02293c6c->retries = 0;
    data_ov004_02293c6c->tgid++;
}
