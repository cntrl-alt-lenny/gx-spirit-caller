#include "../game/ov004_core.h"

int Ov004_ReadConsolesPacket(void) {
    u16 packet[256];
    ConnectScene *scene = &gOv004_Scene;

    if (Wireless_Receive(CHANNEL_LIST, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case PACKET_PLAYER:
        MI_CpuCopyBytes(packet + 1, &scene->opponent, sizeof(Friend));
        gSharedState.opponentLevel = scene->opponent.level;
        gSharedState.nameLanguages[1] = scene->opponent.nameLanguage;
        gSharedState.opponentLooks = scene->opponent.looks;
        strcpy(gSharedState_Player1Name, scene->opponent.name);
        scene->opponent.lastMet = Save_NextLastMetNumber();
        gOv004_Scene.isOpponentKnown = 1;
        break;
    case PACKET_ACCEPT:
        if (gOv004_Scene.isOldGame != 0) {
            gOv004_Scene.answer = packet[1];
            gSharedState.opponentLevel = packet[2];
        } else {
            MI_CpuCopyBytes(packet + 1, &scene->opponent, sizeof(Friend));
            gSharedState.opponentLevel = scene->opponent.level;
            gSharedState.nameLanguages[0] = scene->opponent.nameLanguage;
            gSharedState.opponentLooks = scene->opponent.looks;
            strcpy(gSharedState_PlayerNames[0], scene->opponent.name);
            scene->opponent.lastMet = Save_NextLastMetNumber();
            scene->friendsChanged = 1;
            gOv004_Scene.answer = ANSWER_YES;
        }
        Ov004_CloseDialog(&gOv004_Dialog);
        break;
    case PACKET_REFUSE:
        gOv004_Scene.answer = ANSWER_NO;
        break;
    }
    return 1;
}
