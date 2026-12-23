#pragma thumb on
#include "ov004_aoss.h"
/* Handles the answer to the second request: the networks. */
int func_ov004_021dcf38(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type;
    if (state != 1) { (*failures)++; return state; }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (func_ov004_021dccc8(&ids[1], &message->id) < 0) { (*failures)++; return state; }
    if (func_ov004_021dbd1c(block->length) == 0) { (*failures)++; return state; }
    type = block->type;
    if (type == 7) {
        if (func_ov004_021dbd34(block->value) == -2) func_ov004_021dd590(20);
        else if (func_ov004_021dbd34(block->value) == -3) func_ov004_021dd590(21);
        else func_ov004_021dd590(24);
        return -1;
    }
    func_ov004_021dbe5c(data_ov004_02291d30, 0, 2 * sizeof(AossNetworks));
    if (func_ov004_021dc830(0, (u8 *)block, func_ov004_021dbd1c(message->size), data_ov004_02291d30, data_ov004_022916b0) < 0) {
        (*failures)++;
        return state;
    }
    if ((data_ov004_02291630.received & data_ov004_02291630.wanted) == 0) return state;
    *failures = 0;
    return 2;
}
