/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

/* This console is busy from now on, and the menu follows. */
void Ov004_AcceptRequest(void) {
    ListRow row;

    Ov004_SendPlayerData(PACKET_ACCEPT);
    row.kind = ROW_BUSY;
    row.language = gSharedState.nameLanguages[0];
    strcpy((char *)row.name.text, data_02104b9a[0]);
    Wh_SetGameInfo(&row, 0);
    gOv004_Scene.nextScreen = SCREEN_MENU;
    ++gOv004_Scene.step;
    gOv004_Scene.friendsChanged = 1;
    PLAY_SOUND(SOUND_DECIDE);
}
