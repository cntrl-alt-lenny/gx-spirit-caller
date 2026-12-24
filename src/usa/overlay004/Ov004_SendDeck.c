#include "ov004_wifi_task.h"

int Ov004_SendDeck(int command) {
    char packet[512];

    *(short *)packet = command;
    Duel_GetDeck(gSharedState.player, packet + 2);
    Link_Send(CHANNEL_MENU, packet, DECK_PACKET_SIZE);
    return 1;
}
