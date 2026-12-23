#include "ov004_wifi.h"
#include <nitro/os_time.h>

extern int DWCi_BACKUPlRead(void *settings);

void func_ov004_021fdbd8(ShareWork *work, const ShareParams *params) {
    data_ov004_02293c6c = work;
    func_ov004_021fb8ac((ParentWork *)((u8 *)work + 0xb00));
    data_ov004_02293c6c->tgid = 0;
    data_ov004_02293c6c->channel = 0;
    data_ov004_02293c6c->state = 1;
    data_ov004_02293c6c->prevState = 1;
    data_ov004_02293c6c->timer = 0;
    func_ov004_021fcf58();
    data_ov004_02293c6c->game.programPath = params->programPath;
    data_ov004_02293c6c->game.name = params->name;
    data_ov004_02293c6c->game.introduction = params->introduction;
    data_ov004_02293c6c->game.iconPath = params->iconPath;
    data_ov004_02293c6c->game.palettePath = params->palettePath;
    data_ov004_02293c6c->game.ggid = params->ggid;
    data_ov004_02293c6c->id = params->id;
    data_ov004_02293c6c->game.maxPlayers = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(data_ov004_02293c6c->savedSettings);
    OS_GetTick();
    data_ov004_02293c6c->packets = (LinkPacket *)func_ov004_021f8298();
}
