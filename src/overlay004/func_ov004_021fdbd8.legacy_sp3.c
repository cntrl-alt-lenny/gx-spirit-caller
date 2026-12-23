#include "ov004_wifi.h"

extern unsigned long long func_020930b0(void);
extern int func_020444b0(void *settings);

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
    func_020930b0();
    func_020444b0(data_ov004_02293c6c->savedSettings);
    func_020930b0();
    data_ov004_02293c6c->packets = (LinkPacket *)func_ov004_021f8298();
}
