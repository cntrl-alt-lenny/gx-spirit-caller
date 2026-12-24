#include "../game/ov004_core.h"

#define CARDS_IN_PACKET 64

int Ov004_ReadMenuPacket(void) {
    struct {
        u16 command;
        u16 data[255];
    } packet;
    u16 titles[5];
    u16 ready;
    ConnectScene *scene = &gOv004_Scene;

    if (Link_Receive(CHANNEL_MENU, &packet) == 0) {
        return 0;
    }
    switch (packet.command) {
    case PACKET_READY:
        scene->isOpponentReady = 1;
        Ov004_OpenPanel(PLAYER_OPPONENT);
        Ov004_CloseDialog(&gOv004_Dialog);
        break;
    case PACKET_CHOICE:
        if (IsOldGame() == 0) {
            scene->opponentChoice = packet.data[0];
            scene->opponentDecided = 0;
            Ov004_ShowStatusText(TEXT_OPPONENT_CHOOSES);
            PLAY_SOUND(SOUND_OPPONENT_MOVES);
        }
        break;
    case PACKET_DECIDED:
        scene->opponentChoice = packet.data[0];
        scene->opponentDecided = 1;
        if (IsOldGame() == 0) {
            Ov004_ShowStatusText(TEXT_CHOSEN);
            PLAY_SOUND(SOUND_DECIDE);
        }
        break;
    case PACKET_DECK:
        Duel_SetDeck(0, packet.data);
        packet.command = PACKET_DECK_ANSWER;
        Duel_GetDeck(1, packet.data);
        Link_Send(CHANNEL_MENU, &packet, DECK_PACKET_SIZE);
        break;
    case PACKET_DECK_ANSWER:
        Duel_SetDeck(1, packet.data);
        packet.command = PACKET_RANDOM;
        gSharedState.random = (u16)gSharedState.frame;
        packet.data[0] = gSharedState.random;
        Link_Send(CHANNEL_MENU, &packet, 4);
        break;
    case PACKET_RANDOM:
        gSharedState.random = packet.data[0];
        packet.command = PACKET_RANDOM_ANSWER;
        Link_Send(CHANNEL_MENU, &packet, 2);
        scene->nextScreen = scene->step == STEP_NEXT_DUEL_SENT ? SCREEN_NEXT_DUEL : SCREEN_DUEL;
        break;
    case PACKET_RANDOM_ANSWER:
        scene->nextScreen = scene->step == STEP_NEXT_DUEL_SENT ? SCREEN_NEXT_DUEL : SCREEN_DUEL;
        break;
    case PACKET_RECIPE:
        Duel_SetDeck(0, packet.data);
        scene->nextScreen = SCREEN_RECIPE;
        scene->step = STEP_MENU_START;
        break;
    case PACKET_NO_RECIPE:
        scene->step = STEP_MENU_START;
        scene->opponentChoice = 0;
        scene->choice = 0;
        scene->opponentDecided = 0;
        scene->decided = 0;
        scene->isOpponentReady = 1;
        ready = PACKET_READY;
        Link_Send(CHANNEL_MENU, &ready, sizeof(ready));
        break;
    case PACKET_ASK_TITLES: {
        u32 low, high;

        titles[0] = PACKET_TITLES;
        low = gSave.titles[0];
        titles[1] = low;
        titles[2] = low >> 16;
        high = gSave.titles[1];
        titles[3] = high;
        titles[4] = high >> 16;
        Link_Send(CHANNEL_MENU, titles, sizeof(titles));
        break;
    }
    case PACKET_ASK_CARDS: {
        int i, card;
        u16 page = packet.data[0];

        packet.command = PACKET_CARDS;
        packet.data[0] = packet.data[1] = packet.data[2] = packet.data[3] = 0;
        card = page * CARDS_IN_PACKET;
        for (i = 0; i < CARDS_IN_PACKET; i++, card++) {
            if ((15 << ((i & 1) * 4)) & gSave.cardCounts[card / 2]) {
                packet.data[i >> 4] |= 1 << (i & 15);
            }
        }
        Link_Send(CHANNEL_MENU, &packet, 10);
        break;
    }
    }
    return 1;
}
