#pragma thumb on
#include "ov004_aoss.h"

/* AossValueBlock.type */
#define BLOCK_STATION 1
#define BLOCK_ERROR 7

/* Handles the answer to the first request: the access point's description. */
int Ov004_HandleAossAnswer1(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type, result;

    if (state != 0) {
        (*failures)++;
        return state;
    }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (Ov004_CheckAossAnswerId(&ids[0], &message->id) < 0) {
        (*failures)++;
        return state;
    }
    if (Ov004_AossNtohs(block->length) == 0) {
        (*failures)++;
        return state;
    }
    type = block->type;
    if (type == BLOCK_ERROR) {
        u32 *value = &block->value;
        if (Ov004_AossNtohl(*value) == -2) {
            Ov004_SetAossError(AOSS_ERROR_REFUSED_2);
        } else if (Ov004_AossNtohl(*value) == -3) {
            Ov004_SetAossError(AOSS_ERROR_REFUSED_3);
        } else {
            Ov004_SetAossError(AOSS_ERROR_REFUSED);
        }
        return -1;
    }
    if (type != BLOCK_STATION) {
        (*failures)++;
        return state;
    }
    result = Ov004_ReadAossStation((u8 *)&block->value, (AossStation *)gOv004_AossTexts);
    if (result < 0) {
        if (result == -2) {
            Ov004_SetAossError(22);
            return -1;
        }
        (*failures)++;
        return state;
    }
    gOv004_AossEncrypted = Ov004_CanAossSenderDecrypt(Ov004_AossNtohs(message->flags));
    *failures = 0;
    return 1;
}
