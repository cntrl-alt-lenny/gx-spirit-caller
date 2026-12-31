#pragma thumb on
#include "ov004_aoss.h"

/* Handles a received packet and returns the next state. */
int Ov004_HandleAossPacket(int state, AossPacket *packet, int *failures, AossId *ids, int socket) {
    AossMessage *message = (AossMessage *)packet->data;

    if (Ov004_AossNtohs(message->version) < 1) {
        (*failures)++;
        return state;
    }
    if (message->type != 17) {
        (*failures)++;
        return state;
    }
    if (Ov004_OpenAossMessage((AossMessage *)packet->data) > 0) {
        (*failures)++;
        return state;
    }
    switch (Ov004_AossNtohs(message->command)) {
    case 0x1010:
        state = Ov004_HandleAossAnswer1(state, packet, failures, ids);
        break;
    case 0x2010:
        state = Ov004_HandleAossAnswer2(state, packet, failures, ids);
        break;
    case 0x3010:
        state = Ov004_HandleAossAnswer3(state, packet, failures, ids);
        break;
    }
    return state;
}
