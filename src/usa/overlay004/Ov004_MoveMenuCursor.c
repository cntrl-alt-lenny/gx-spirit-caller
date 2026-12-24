#include "../game/ov004_core.h"

void Ov004_MoveMenuCursor(int choice) {
    ConnectScene *scene = &gOv004_Scene;
    int newChoice = choice;

    if (choice < 0) {
        return;
    }
    if (choice >= MENU_SEND_RECIPE) {
        newChoice = Ov004_IsRecipeOffered() + MENU_SEND_RECIPE;
    }
    if (scene->choice == newChoice) {
        return;
    }
    {
        u16 packet[2];

        packet[0] = PACKET_CHOICE;
        packet[1] = newChoice;
        Link_Send(CHANNEL_MENU, packet, sizeof(packet));
        scene->choice = newChoice;
        PLAY_SOUND(SOUND_CURSOR);
    }
}
