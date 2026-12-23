#include "ov004_wifi.h"
#include <nitro/os_time.h>

extern int DWCi_BACKUPlRead(void *settings);

void func_ov004_021fd978(ShareWork *work, const ShareParams *params) {
    data_ov004_02293a0c = work;
    func_ov004_021fb64c((ParentWork *)((u8 *)work + 0xb00));
    data_ov004_02293a0c->tgid = 0;
    data_ov004_02293a0c->channel = 0;
    data_ov004_02293a0c->state = 1;
    data_ov004_02293a0c->prevState = 1;
    data_ov004_02293a0c->timer = 0;
    func_ov004_021fccf8();
    data_ov004_02293a0c->game.programPath = params->programPath;
    data_ov004_02293a0c->game.name = params->name;
    data_ov004_02293a0c->game.introduction = params->introduction;
    data_ov004_02293a0c->game.iconPath = params->iconPath;
    data_ov004_02293a0c->game.palettePath = params->palettePath;
    data_ov004_02293a0c->game.ggid = params->ggid;
    data_ov004_02293a0c->id = params->id;
    data_ov004_02293a0c->game.maxPlayers = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(data_ov004_02293a0c->savedSettings);
    OS_GetTick();
    data_ov004_02293a0c->packets = (LinkPacket *)func_ov004_021f8038();
}
