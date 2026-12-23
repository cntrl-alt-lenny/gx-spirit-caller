#include "ov004_wifi.h"

extern unsigned long long func_02092fc8(void);
extern int func_02044460(void *settings);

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
    func_02092fc8();
    func_02044460(data_ov004_02293a0c->savedSettings);
    func_02092fc8();
    data_ov004_02293a0c->packets = (LinkPacket *)func_ov004_021f8038();
}
