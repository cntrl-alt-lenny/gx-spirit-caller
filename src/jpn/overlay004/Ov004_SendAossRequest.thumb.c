#pragma thumb on
#include "ov004_aoss.h"

/* Sends the request for the current state. */
int Ov004_SendAossRequest(int state, AossPeer *peer, AossId *ids, int socket) {
    switch (state) {
    case 0:
        Ov004_ReportAossStep(2);
        return Ov004_SendAossRequest1(peer, ids, socket);
    case 1:
        Ov004_ReportAossStep(3);
        return Ov004_SendAossRequest2(peer, ids, socket);
    case 2:
        Ov004_ReportAossStep(5);
        return Ov004_SendAossRequest3(peer, ids, socket);
    }
    return -1;
}
