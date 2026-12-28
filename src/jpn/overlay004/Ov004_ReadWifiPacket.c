#include "ov004_wifi_task.h"

int Ov004_ReadWifiPacket(void) {
    struct {
        u16 command;
        u8 data[510];
    } packet;
    ConnectScene *scene = &gOv004_Scene;

    if (!Link_Receive(CHANNEL_MENU, &packet)) {
        return 0;
    }
    switch (packet.command) {
    case PACKET_READY:
        scene->isOpponentReady = 1;
        break;
    case PACKET_CHOICE:
        scene->opponentChoice = *(u16 *)packet.data;
        scene->opponentDecided = 0;
        Ov004_ShowStatusText(TEXT_OPPONENT_CHOOSES);
        PLAY_SOUND(SOUND_OPPONENT_MOVES);
        break;
    case PACKET_DECIDED:
        if (*(u16 *)packet.data == NO_CHOICE) {
            scene->isLeaving = 1;
            Ov004_SetNextScreen(SCREEN_MENU);
            PLAY_SOUND(SOUND_RETURN);
        } else {
            scene->opponentChoice = *(u16 *)packet.data;
            scene->opponentDecided = 1;
            Ov004_ShowStatusText(TEXT_CHOSEN);
            PLAY_SOUND(SOUND_DECIDE);
        }
        break;
    case PACKET_PLAYER:
        Ov004_TakeOpponentData(1, (char *)&packet);
        gOv004_Scene.isOpponentKnown = 1;
        if (scene->screen != SCREEN_LIST) {
            Ov004_OpenPanel(PLAYER_SELF);
            Ov004_OpenPanel(PLAYER_OPPONENT);
        }
        PLAY_SOUND(SOUND_CONNECTED);
        Ov004_SendPlayerDataWifi(PACKET_ACCEPT);
        if (Ov004_FindFriend(&scene->opponent) >= 0) {
            scene->friendsChanged = 1;
            Ov004_MergeFriends(&scene->opponent);
        }
        break;
    case PACKET_ACCEPT:
        Ov004_TakeOpponentData(0, (char *)&packet);
        gOv004_Scene.isOpponentKnown = 1;
        if (scene->screen != SCREEN_LIST) {
            Ov004_OpenPanel(PLAYER_SELF);
            Ov004_OpenPanel(PLAYER_OPPONENT);
        }
        PLAY_SOUND(SOUND_CONNECTED);
        Ov004_SendDeck(PACKET_DECK);
        if (Ov004_FindFriend(&scene->opponent) >= 0) {
            scene->friendsChanged = 1;
            Ov004_MergeFriends(&scene->opponent);
        }
        break;
    case PACKET_DECK:
        Duel_SetDeck(!Dwc_GetLocalPlayerId(), packet.data);
        Ov004_SendDeck(PACKET_DECK_ANSWER);
        break;
    case PACKET_DECK_ANSWER:
        Duel_SetDeck(!Dwc_GetLocalPlayerId(), packet.data);
        packet.command = PACKET_RANDOM;
        *(u16 *)packet.data = gSharedState.random = (u16)gSharedState.frame;
        Link_Send(CHANNEL_MENU, &packet, 4);
        break;
    case PACKET_RANDOM:
        gSharedState.random = *(u16 *)packet.data;
        packet.command = PACKET_RANDOM_ANSWER;
        Link_Send(CHANNEL_MENU, &packet, 2);
        /* fall through: from here both consoles go on the same way */
    case PACKET_RANDOM_ANSWER:
        if (scene->screen == SCREEN_MENU || Ov004_IsMatchRunning()) {
            scene->answer = ANSWER_YES;
        } else {
            scene->nextScreen = SCREEN_FRIEND_MENU;
            scene->isOpponentReady = 1;
        }
        break;
    }
    return 1;
}
