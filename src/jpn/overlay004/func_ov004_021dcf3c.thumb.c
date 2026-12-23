#pragma thumb on
#include "ov004_aoss.h"
/* Handles a received packet and returns the next state. */
int func_ov004_021dcf3c(int state, AossPacket *packet, int *failures, AossId *ids, int socket) {
    AossMessage *message = (AossMessage *)packet->data;
    if (func_ov004_021dbb08(message->version) < 1) { (*failures)++; return state; }
    if (message->type != 17) { (*failures)++; return state; }
    if (func_ov004_021dcb50((AossMessage *)packet->data) > 0) { (*failures)++; return state; }
    switch (func_ov004_021dbb08(message->command)) {
    case 0x1010: state = func_ov004_021dce2c(state, packet, failures, ids); break;
    case 0x2010: state = func_ov004_021dcd24(state, packet, failures, ids); break;
    case 0x3010: state = func_ov004_021dcc60(state, packet, failures, ids); break;
    }
    return state;
}
