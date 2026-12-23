#include "ov004_wifi.h"

extern u16 WM_GetNextTgid(void);

void func_ov004_021fd7d8(void) {
    func_ov004_021fc074(data_ov004_02293a0c->game.ggid);
    data_ov004_02293a0c->state = 1;
    data_ov004_02293a0c->tgid = WM_GetNextTgid();
    func_02094688(data_ov004_02293a0c->packets, data_ov004_02293a0c->myInfo, 0x40);
    data_ov004_02293a0c->connected = 0;
    data_ov004_02293a0c->retries = 0;
    data_ov004_02293a0c->tgid++;
}
