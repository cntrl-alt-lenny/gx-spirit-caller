#include "../game/ov004_core.h"

void Ov004_LeaveTrade(void) {
    short packet;

    gOv004_Scene.nextScreen = SCREEN_MENU;
    gOv004_Scene.step = STEP_MENU_START;
    packet = PACKET_TRADE_END;
    Wireless_Send(CHANNEL_TRADE, &packet, sizeof(packet));
    PLAY_SOUND(SOUND_RETURN);
}
