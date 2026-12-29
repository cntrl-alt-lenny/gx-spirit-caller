#include "../game/ov002_turn.h"
#include "../game/ov002_duel_link.h"

void Ov002_SendShortLinkMessage(int message, int first, int second, int third) {
    unsigned short packet[4];

    packet[0] = message;
    packet[1] = first;
    packet[2] = second;
    packet[3] = third;
    Ov002_SendLinkMessage(message, -1, &packet[1], 6);
}
