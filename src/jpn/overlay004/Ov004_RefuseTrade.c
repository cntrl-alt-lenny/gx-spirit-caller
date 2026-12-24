#include "../game/ov004_core.h"

void Ov004_RefuseTrade(void) {
    u16 packet[2];

    packet[0] = PACKET_TRADE_AGREE;
    packet[1] = 0;
    Wireless_Send(CHANNEL_TRADE, packet, sizeof(packet));
    if (gOv004_Scene.step == STEP_TRADE_AGREE) {
        if (gOv004_Scene.isOldGame == 0) {
            Ov004_FinishTrade(0);
        } else {
            Ov004_FinishOldGameTrade(0);
        }
    }
    PLAY_SOUND(SOUND_RETURN);
}
