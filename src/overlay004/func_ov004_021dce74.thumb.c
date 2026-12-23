#pragma thumb on
#include "ov004_aoss.h"
/* Handles the answer to the last request: a block of type 7 with the outcome. */
int func_ov004_021dce74(int state, AossPacket *packet, int *failures, AossId *ids) {
    AossMessage *message;
    AossValueBlock *block;
    if (state != 2) { (*failures)++; return state; }
    message = (AossMessage *)packet->data;
    block = (AossValueBlock *)&packet->data[sizeof(AossMessage)];
    if (func_ov004_021dccc8(&ids[2], &message->id) < 0) { (*failures)++; return state; }
    if (block->type != 7) { (*failures)++; return state; }
    if (func_ov004_021dbd1c(block->length) == 0) { (*failures)++; return state; }
    if (func_ov004_021dbd34(block->value) == 0) return 100;
    if (func_ov004_021dbd34(block->value) == -2) { func_ov004_021dd590(20); return -1; }
    if (func_ov004_021dbd34(block->value) == -3) { func_ov004_021dd590(21); return -1; }
    func_ov004_021dd590(24);
    return -1;
}
