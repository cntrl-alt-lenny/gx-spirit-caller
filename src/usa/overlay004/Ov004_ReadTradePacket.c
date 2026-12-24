#include "../game/ov004_core.h"

#define OPPONENT_CARD(i) ((int *)scene)[(i) + SCENE_WORD(cards[PLAYER_OPPONENT])]

int Ov004_ReadTradePacket(void) {
    u16 packet[256];
    ConnectScene *scene = &gOv004_Scene;
    int i;

    if (Wireless_Receive(CHANNEL_TRADE, packet) == 0) {
        return 0;
    }
    switch (packet[0]) {
    case PACKET_TRADE_END:
        scene->nextScreen = SCREEN_MENU;
        scene->step = STEP_MENU_START;
        break;
    case PACKET_TRUNK:
        scene->isOpponentInTrunk = 1;
        scene->cardCount[PLAYER_OPPONENT] = 0;
        scene->hasSelected[PLAYER_SELF] = 0;
        scene->hasSelected[PLAYER_OPPONENT] = 0;
        break;
    case PACKET_TRADE_CARDS:
        scene->isOpponentInTrunk = 0;
        scene->cardCount[PLAYER_OPPONENT] = packet[1];
        scene->selectedCard[PLAYER_OPPONENT] = 0;
        for (i = 0; i < scene->cardCount[PLAYER_OPPONENT]; i++) {
            OPPONENT_CARD(i) = packet[i + 2];
            Ov004_LoadTradeCard(i + TRADE_CARDS, OPPONENT_CARD(i));
        }
        break;
    case PACKET_TRADE_CHOICE:
        scene->selectedCard[PLAYER_SELF] = packet[1];
        scene->hasSelected[PLAYER_OPPONENT] = 1;
        PLAY_SOUND(SOUND_DECIDE);
        break;
    case PACKET_TRADE_AGREE:
        if (packet[1] != 0) {
            scene->hasAgreed[PLAYER_OPPONENT] = 1;
            PLAY_SOUND(SOUND_DECIDE);
        } else {
            if (scene->step == STEP_TRADE_AGREE) {
                Ov004_FinishTrade(0);
            }
            PLAY_SOUND(SOUND_RETURN);
        }
        break;
    case PACKET_TRADE_DONE:
        if (Wireless_IsParent() == 0) {
            Wireless_Send(CHANNEL_TRADE, packet, 2);
        }
        Ov004_FinishTrade(1);
        break;
    }
    return 1;
}
