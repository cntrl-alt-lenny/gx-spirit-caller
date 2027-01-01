#pragma thumb on
#include "ov004_aoss.h"

/* Handles the answer to the last request: a block of type 7 with the outcome. */
int Ov004_HandleAossAnswer3(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;

    if (state != 2) {
        (*failures)++;
        return state;
    }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (Ov004_CheckAossAnswerId(&ids[2], &message->id) < 0) {
        (*failures)++;
        return state;
    }
    if (block->type != 7) {
        (*failures)++;
        return state;
    }
    if (Ov004_AossNtohs(block->length) == 0) {
        (*failures)++;
        return state;
    }
    if (Ov004_AossNtohl(block->value) == 0) {
        return 100;
    }
    if (Ov004_AossNtohl(block->value) == -2) {
        Ov004_SetAossError(AOSS_ERROR_REFUSED_2);
        return -1;
    }
    if (Ov004_AossNtohl(block->value) == -3) {
        Ov004_SetAossError(AOSS_ERROR_REFUSED_3);
        return -1;
    }
    Ov004_SetAossError(AOSS_ERROR_REFUSED);
    return -1;
}
