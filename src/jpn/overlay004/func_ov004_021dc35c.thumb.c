#pragma thumb on
#include "ov004_aoss.h"
/* Sends the second request: the ciphers wanted. */
int func_ov004_021dc35c(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossValueBlock block;
    AossMessage *message = (AossMessage *)data_ov004_022913b8;

    func_ov004_021dbc48(&block, 0, sizeof(block));
    func_ov004_021dbc48(message, 0, 1500);
    block.type = 2;
    block.pad = 0;
    block.length = func_ov004_021dbb58(4);
    block.value = data_ov004_022913d0.wanted;
    block.value = func_ov004_021dbb70(block.value);
    size = 8;
    func_ov004_021dc204(data_ov004_022913a4, message->data, &block, &size, &flags, &checksum);
    func_ov004_021dbc54(&id, &ids[1], 8);
    if (func_ov004_021dbe0c(&id, 8, data_ov004_0220a098, 6) != 0) {
        func_ov004_021dd37c(2);
        return -1;
    }
    func_ov004_021dc1a4(message, 0x2000, size, flags, checksum, 17, &id);
    size += 24;
    func_ov004_021dc13c(message, size, 0, socket);
    return 0;
}
