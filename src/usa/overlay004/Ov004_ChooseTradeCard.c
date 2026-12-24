/* USA: selectedCard[1] is at 0x0220ef08, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_ChooseTradeCard(void) {
    u16 packet[2];
    int *selected = &gOv004_Scene.selectedCard[PLAYER_OPPONENT];

    packet[0] = PACKET_TRADE_CHOICE;
    *selected = gOv004_Scene.cursorColumn;
    packet[1] = *selected;
    Wireless_Send(CHANNEL_TRADE, packet, sizeof(packet));
    gOv004_Scene.hasSelected[PLAYER_SELF] = 1;
    PLAY_SOUND(SOUND_DECIDE);
}
