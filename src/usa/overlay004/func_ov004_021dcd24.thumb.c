#pragma thumb on
#include "ov004_aoss.h"
/* Handles the answer to the second request: the networks. */
int func_ov004_021dcd24(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    int type;
    if (state != 1) { (*failures)++; return state; }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (func_ov004_021dcab4(&ids[1], &message->id) < 0) { (*failures)++; return state; }
    if (func_ov004_021dbb08(block->length) == 0) { (*failures)++; return state; }
    type = block->type;
    if (type == 7) {
        if (func_ov004_021dbb20(block->value) == -2) func_ov004_021dd37c(20);
        else if (func_ov004_021dbb20(block->value) == -3) func_ov004_021dd37c(21);
        else func_ov004_021dd37c(24);
        return -1;
    }
    func_ov004_021dbc48(data_ov004_02291ad0, 0, 2 * sizeof(AossNetworks));
    if (func_ov004_021dc61c(0, (u8 *)block, func_ov004_021dbb08(message->size), data_ov004_02291ad0, data_ov004_02291450) < 0) {
        (*failures)++;
        return state;
    }
    if ((data_ov004_022913d0.received & data_ov004_022913d0.wanted) == 0) return state;
    *failures = 0;
    return 2;
}
