/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_AgreeToTrade(void) {
    ConnectScene *scene = &gOv004_Scene;
    short packet[2];

    packet[0] = PACKET_TRADE_AGREE;
    packet[1] = 1;
    Wireless_Send(CHANNEL_TRADE, packet, sizeof(packet));
    gOv004_Scene.hasAgreed[PLAYER_SELF] = 1;
    PLAY_SOUND(SOUND_DECIDE);
    if (scene->isOldGame != 0) {
        scene->step = STEP_TRADE_PAID;
        return;
    }
    Ov004_ShowTradeText(TEXT_WAITING_FOR_RESPONSE);
}
