#include "../game/ov004_core.h"

/* The other game chooses the card, and the player pays for it: the two lists are the same. */
int Ov004_ReadOldGameTradePacket(void) {
    u16 packet[256];
    char text[128];
    ConnectScene *scene = &gOv004_Scene;
    int i;
    u32 price;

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
        scene->cardCount[PLAYER_SELF] = packet[1];
        scene->selectedCard[PLAYER_SELF] = 0;
        for (i = 0; i < scene->cardCount[PLAYER_OPPONENT]; i++) {
            scene->cards[PLAYER_OPPONENT][i] = packet[i + 2];
            scene->cards[PLAYER_SELF][i] = scene->cards[PLAYER_OPPONENT][i];
            Ov004_LoadTradeCard(i + TRADE_CARDS, scene->cards[PLAYER_OPPONENT][i]);
        }
        scene->step = STEP_TRADE_START;
        break;
    case PACKET_TRADE_CHOICE:
        scene->selectedCard[PLAYER_SELF] = packet[1];
        scene->hasSelected[PLAYER_OPPONENT] = 1;
        PLAY_SOUND(SOUND_DECIDE);
        scene->cursorColumn = scene->selectedCard[PLAYER_SELF];
        scene->selectedCard[PLAYER_OPPONENT] = scene->selectedCard[PLAYER_SELF];
        Ov004_ChooseTradeCard();
        break;
    case PACKET_TRADE_AGREE:
        if (packet[1] != 0) {
            price = OLD_GAME_PRICE(
                scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]]);
            Ov004_ShowCard(scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]]);
            if (price <= gSave.points) {
                OS_SPrintf(text, GameText_Get(TEXT_CARD_PRICE), price);
                Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_YES_NO);
            } else {
                OS_SPrintf(text, GameText_Get(TEXT_CARD_TOO_EXPENSIVE), price);
                Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_OK);
            }
            scene->hasAgreed[PLAYER_OPPONENT] = 1;
            PLAY_SOUND(SOUND_DECIDE);
            scene->step = STEP_TRADE_AGREE;
        } else {
            if (scene->step == STEP_TRADE_AGREE) {
                Ov004_FinishOldGameTrade(0);
            }
            PLAY_SOUND(SOUND_RETURN);
        }
        break;
    case PACKET_TRADE_DONE:
        if (Wireless_IsParent() == 0) {
            Wireless_Send(CHANNEL_TRADE, packet, 2);
        }
        Ov004_FinishOldGameTrade(1);
        break;
    }
    return 1;
}
