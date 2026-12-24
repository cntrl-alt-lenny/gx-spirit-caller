/* JPN: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_OpenTrunk(void) {
    short packet;

    gOv004_Scene.pressed = 1;
    gOv004_Scene.nextScreen = SCREEN_TRUNK;
    packet = PACKET_TRUNK;
    Wireless_Send(CHANNEL_TRADE, &packet, sizeof(packet));
    gOv004_Scene.hasSelected[PLAYER_OPPONENT] = 0;
    PLAY_SOUND(SOUND_DECIDE);
}
