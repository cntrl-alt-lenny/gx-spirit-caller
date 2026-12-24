#include "../game/ov004_core.h"

void Ov004_DecideFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    u16 packet[2];

    scene->decided = 1;
    packet[0] = PACKET_DECIDED;
    packet[1] = scene->choice;
    Link_Send(CHANNEL_MENU, packet, sizeof(packet));
    scene->isChoicePressed = 1;
    PLAY_SOUND(SOUND_DECIDE);
}
