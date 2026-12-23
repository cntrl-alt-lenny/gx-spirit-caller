#pragma thumb on
#include "ov004_aoss.h"
/* Handles the answer to the first request: the access point's description. */
int func_ov004_021dce2c(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type, result;
    if (state != 0) { (*failures)++; return state; }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (func_ov004_021dcab4(&ids[0], &message->id) < 0) { (*failures)++; return state; }
    if (func_ov004_021dbb08(block->length) == 0) { (*failures)++; return state; }
    type = block->type;
    if (type == 7) {
        u32 *value = &block->value;
        if (func_ov004_021dbb20(*value) == -2) func_ov004_021dd37c(20);
        else if (func_ov004_021dbb20(*value) == -3) func_ov004_021dd37c(21);
        else func_ov004_021dd37c(24);
        return -1;
    }
    if (type != 1) { (*failures)++; return state; }
    result = func_ov004_021dc9dc((u8 *)&block->value, (AossStation *)data_ov004_02291450);
    if (result < 0) {
        if (result == -2) { func_ov004_021dd37c(22); return -1; }
        (*failures)++;
        return state;
    }
    data_ov004_022913a4 = func_ov004_021dc60c(func_ov004_021dbb08(message->flags));
    *failures = 0;
    return 1;
}
