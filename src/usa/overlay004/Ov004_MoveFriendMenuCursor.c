#include "../game/ov004_core.h"

void Ov004_MoveFriendMenuCursor(int choice) {
    ConnectScene *scene = &gOv004_Scene;

    if (choice < 0) {
        return;
    }
    if (scene->choice == choice) {
        return;
    }
    {
        u16 packet[2];

        packet[0] = PACKET_CHOICE;
        packet[1] = choice;
        Link_Send(CHANNEL_MENU, packet, sizeof(packet));
        scene->choice = choice;
        PLAY_SOUND(SOUND_CURSOR);
    }
}
