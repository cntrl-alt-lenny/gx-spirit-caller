#pragma thumb on
#include "ov004_aoss.h"
/* Sends the last request, which has no contents. */
int func_ov004_021dc2ec(AossPeer *peer, AossId *ids, int socket) {
    AossId id;
    AossMessage *message = (AossMessage *)data_ov004_022913b8;
    func_ov004_021dbc48(message, 0, 1500);
    func_ov004_021dbc54(&id, &ids[2], 8);
    func_ov004_021dbe0c(&id, 8, data_ov004_0220a098, func_ov004_021dbaf4(data_ov004_0220a098));
    func_ov004_021dc1a4(message, 0x3000, 0, 0, 0, 17, &id);
    func_ov004_021dc13c(message, sizeof(AossMessage), 0, socket);
    return 0;
}
