#pragma thumb on
#include "ov004_aoss.h"
/* Fills the header of a message. */
void func_ov004_021dc3b8(AossMessage *message, int command, int size, int flags, s8 checksum, s8 type, const void *id) {
    message->version = func_ov004_021dbd6c(1);
    message->unk2 = 0;
    message->unk4 = 0;
    message->command = func_ov004_021dbd6c(command);
    message->unk8 = 0;
    message->size = func_ov004_021dbd6c(size);
    message->flags = func_ov004_021dbd6c(flags);
    message->checksum = checksum;
    message->type = type;
    func_ov004_021dbe68(&message->id, id, 8);
}
