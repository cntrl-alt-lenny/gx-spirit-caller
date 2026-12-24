#include "../game/ov004_core.h"

void Ov004_TakeBackFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;
    u16 packet[2];

    scene->decided = 0;
    packet[0] = PACKET_CHOICE;
    packet[1] = scene->choice;
    Link_Send(CHANNEL_MENU, packet, sizeof(packet));
    PLAY_SOUND(SOUND_RETURN);
}
