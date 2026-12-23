#pragma thumb on
#include "ov004_aoss.h"
/* Sends the last request, which has no contents. */
int func_ov004_021dc500(AossPeer *peer, AossId *ids, int socket) {
    AossId id;
    AossMessage *message = (AossMessage *)data_ov004_02291618;
    func_ov004_021dbe5c(message, 0, 1500);
    func_ov004_021dbe68(&id, &ids[2], 8);
    func_ov004_021dc020(&id, 8, data_ov004_0220a2f8, func_ov004_021dbd08(data_ov004_0220a2f8));
    func_ov004_021dc3b8(message, 0x3000, 0, 0, 0, 17, &id);
    func_ov004_021dc350(message, sizeof(AossMessage), 0, socket);
    return 0;
}
