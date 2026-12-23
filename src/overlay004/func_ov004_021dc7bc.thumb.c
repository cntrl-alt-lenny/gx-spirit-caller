#pragma thumb on
#include "ov004_aoss.h"
/* Sends the request for the current state. */
int func_ov004_021dc7bc(int state, AossPeer *peer, AossId *ids, int socket) {
    switch (state) {
    case 0:
        func_ov004_021dd20c(2);
        return func_ov004_021dc664(peer, ids, socket);
    case 1:
        func_ov004_021dd20c(3);
        return func_ov004_021dc570(peer, ids, socket);
    case 2:
        func_ov004_021dd20c(5);
        return func_ov004_021dc500(peer, ids, socket);
    }
    return -1;
}
