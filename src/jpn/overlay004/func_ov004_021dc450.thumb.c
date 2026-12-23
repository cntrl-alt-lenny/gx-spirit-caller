#pragma thumb on
#include "ov004_aoss.h"
/* Sends the first request: who is asking. */
int func_ov004_021dc450(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossMessage *message = (AossMessage *)data_ov004_022913b8;
    AossBlock *block;
    u8 *data;

    func_ov004_021dbc48(message, 0, 1500);
    block = func_ov004_021de03c(0x210);
    if (block == 0) {
        func_ov004_021dd37c(2);
        return -1;
    }
    func_ov004_021dbc48(block, 0, 0x210);
    data = message->data;
    func_ov004_021dbc54(&data_ov004_022913bc, ids, 8);
    func_ov004_021dbc54(&id, &data_ov004_022913bc, 8);
    size = func_ov004_021dc260(block->data);
    if (size < 0) {
        func_ov004_021dd37c(3);
        if (block != 0) func_ov004_021de028(block);
        return -1;
    }
    block->type = 0;
    block->length = func_ov004_021dbb58(size);
    size += 4;
    func_ov004_021dc204(0, data, block, &size, &flags, &checksum);
    flags |= 0x10;
    if (func_ov004_021dbe0c(&id, 8, data_ov004_0220a098, 6) != 0) {
        func_ov004_021dd37c(2);
        if (block != 0) func_ov004_021de028(block);
        return -1;
    }
    func_ov004_021dc1a4(message, 0x1000, size, flags, checksum, 17, &id);
    size += 24;
    func_ov004_021dc13c(message, size, 0xff, socket);
    if (block != 0) func_ov004_021de028(block);
    return 0;
}
