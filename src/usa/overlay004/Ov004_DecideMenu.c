#include "../game/ov004_core.h"

/* "Nightmare Troubadour" can only trade. */
void Ov004_DecideMenu(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->isOldGame != 0) {
        int choice = scene->choice;

        if (choice == MENU_TRADE) {
            u16 packet[2];

            scene->decided = 1;
            packet[0] = PACKET_DECIDED;
            packet[1] = choice;
            Link_Send(CHANNEL_MENU, packet, sizeof(packet));
            scene->isChoicePressed = 1;
            PLAY_SOUND(SOUND_DECIDE);
        } else {
            PLAY_SOUND(SOUND_UNABLE);
        }
    } else {
        u16 packet[2];
        int choice;

        scene->decided = 1;
        choice = scene->choice;
        if (choice >= MENU_SEND_RECIPE) {
            choice = Ov004_IsRecipeOffered() + MENU_SEND_RECIPE;
            scene->choice = choice;
        }
        packet[0] = PACKET_DECIDED;
        packet[1] = scene->choice;
        Link_Send(CHANNEL_MENU, packet, sizeof(packet));
        scene->isChoicePressed = 1;
        PLAY_SOUND(SOUND_DECIDE);
    }
}
