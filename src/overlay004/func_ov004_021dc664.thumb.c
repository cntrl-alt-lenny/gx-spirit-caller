#pragma thumb on
#include "ov004_aoss.h"
/* Sends the first request: who is asking. */
int func_ov004_021dc664(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossMessage *message = (AossMessage *)data_ov004_02291618;
    AossBlock *block;
    u8 *data;

    func_ov004_021dbe5c(message, 0, 1500);
    block = func_ov004_021de250(0x210);
    if (block == 0) {
        func_ov004_021dd590(2);
        return -1;
    }
    func_ov004_021dbe5c(block, 0, 0x210);
    data = message->data;
    func_ov004_021dbe68(&data_ov004_0229161c, ids, 8);
    func_ov004_021dbe68(&id, &data_ov004_0229161c, 8);
    size = func_ov004_021dc474(block->data);
    if (size < 0) {
        func_ov004_021dd590(3);
        if (block != 0) func_ov004_021de23c(block);
        return -1;
    }
    block->type = 0;
    block->length = func_ov004_021dbd6c(size);
    size += 4;
    func_ov004_021dc418(0, data, block, &size, &flags, &checksum);
    flags |= 0x10;
    if (func_ov004_021dc020(&id, 8, data_ov004_0220a2f8, 6) != 0) {
        func_ov004_021dd590(2);
        if (block != 0) func_ov004_021de23c(block);
        return -1;
    }
    func_ov004_021dc3b8(message, 0x1000, size, flags, checksum, 17, &id);
    size += 24;
    func_ov004_021dc350(message, size, 0xff, socket);
    if (block != 0) func_ov004_021de23c(block);
    return 0;
}
