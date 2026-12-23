#pragma thumb on
#include "ov004_aoss.h"
/* Handles the answer to the first request: the access point's description. */
int func_ov004_021dd040(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type, result;
    if (state != 0) { (*failures)++; return state; }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (func_ov004_021dccc8(&ids[0], &message->id) < 0) { (*failures)++; return state; }
    if (func_ov004_021dbd1c(block->length) == 0) { (*failures)++; return state; }
    type = block->type;
    if (type == 7) {
        u32 *value = &block->value;
        if (func_ov004_021dbd34(*value) == -2) func_ov004_021dd590(20);
        else if (func_ov004_021dbd34(*value) == -3) func_ov004_021dd590(21);
        else func_ov004_021dd590(24);
        return -1;
    }
    if (type != 1) { (*failures)++; return state; }
    result = func_ov004_021dcbf0((u8 *)&block->value, (AossStation *)data_ov004_022916b0);
    if (result < 0) {
        if (result == -2) { func_ov004_021dd590(22); return -1; }
        (*failures)++;
        return state;
    }
    data_ov004_02291604 = func_ov004_021dc820(func_ov004_021dbd1c(message->flags));
    *failures = 0;
    return 1;
}
