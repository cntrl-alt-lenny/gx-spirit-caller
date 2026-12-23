#pragma thumb on
#include "ov004_aoss.h"
/* Fills the header of a message. */
void func_ov004_021dc1a4(AossMessage *message, int command, int size, int flags, s8 checksum, s8 type, const void *id) {
    message->version = func_ov004_021dbb58(1);
    message->unk2 = 0;
    message->unk4 = 0;
    message->command = func_ov004_021dbb58(command);
    message->unk8 = 0;
    message->size = func_ov004_021dbb58(size);
    message->flags = func_ov004_021dbb58(flags);
    message->checksum = checksum;
    message->type = type;
    func_ov004_021dbc54(&message->id, id, 8);
}
