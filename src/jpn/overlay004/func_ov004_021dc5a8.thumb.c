#pragma thumb on
#include "ov004_aoss.h"
/* Sends the request for the current state. */
int func_ov004_021dc5a8(int state, AossPeer *peer, AossId *ids, int socket) {
    switch (state) {
    case 0:
        func_ov004_021dcff8(2);
        return func_ov004_021dc450(peer, ids, socket);
    case 1:
        func_ov004_021dcff8(3);
        return func_ov004_021dc35c(peer, ids, socket);
    case 2:
        func_ov004_021dcff8(5);
        return func_ov004_021dc2ec(peer, ids, socket);
    }
    return -1;
}
