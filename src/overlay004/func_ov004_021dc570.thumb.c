#pragma thumb on
#include "ov004_aoss.h"
/* Sends the second request: the ciphers wanted. */
int func_ov004_021dc570(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossValueBlock block;
    AossMessage *message = (AossMessage *)data_ov004_02291618;

    func_ov004_021dbe5c(&block, 0, sizeof(block));
    func_ov004_021dbe5c(message, 0, 1500);
    block.type = 2;
    block.pad = 0;
    block.length = func_ov004_021dbd6c(4);
    block.value = data_ov004_02291630.wanted;
    block.value = func_ov004_021dbd84(block.value);
    size = 8;
    func_ov004_021dc418(data_ov004_02291604, message->data, &block, &size, &flags, &checksum);
    ids++;
    func_ov004_021dbe68(&id, ids, 8);
    if (func_ov004_021dc020(&id, 8, data_ov004_0220a2f8, 6) != 0) {
        func_ov004_021dd590(2);
        return -1;
    }
    func_ov004_021dc3b8(message, 0x2000, size, flags, checksum, 17, &id);
    size += 24;
    func_ov004_021dc350(message, size, 0, socket);
    return 0;
}
