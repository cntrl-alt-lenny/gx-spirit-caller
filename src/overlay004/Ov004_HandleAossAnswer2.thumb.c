#pragma thumb on
#include "ov004_aoss.h"

/* AossValueBlock.type */
#define BLOCK_ERROR 7

/* Handles the answer to the second request: the networks. */
int Ov004_HandleAossAnswer2(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type;

    if (state != 1) {
        (*failures)++;
        return state;
    }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (Ov004_CheckAossAnswerId(&ids[1], &message->id) < 0) {
        (*failures)++;
        return state;
    }
    if (Ov004_AossNtohs(block->length) == 0) {
        (*failures)++;
        return state;
    }
    type = block->type;
    if (type == BLOCK_ERROR) {
        if (Ov004_AossNtohl(block->value) == -2) {
            Ov004_SetAossError(AOSS_ERROR_REFUSED_2);
        } else if (Ov004_AossNtohl(block->value) == -3) {
            Ov004_SetAossError(AOSS_ERROR_REFUSED_3);
        } else {
            Ov004_SetAossError(AOSS_ERROR_REFUSED);
        }
        return -1;
    }
    Ov004_AossMemset(gOv004_AossNetworks, 0, sizeof(gOv004_AossNetworks));
    if (Ov004_ReadAossNetworks(0, (u8 *)block, Ov004_AossNtohs(message->size), gOv004_AossNetworks,
                               gOv004_AossTexts) < 0) {
        (*failures)++;
        return state;
    }
    if ((gOv004_AossSession.received & gOv004_AossSession.wanted) == 0) {
        return state;
    }
    *failures = 0;
    return 2;
}
