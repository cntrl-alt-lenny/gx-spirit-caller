#pragma thumb on
#include "ov004_aoss.h"

/* Fills the header of a message. */
void Ov004_FillAossHeader(AossMessage *message, int command, int size, int flags, s8 checksum,
                          s8 type, const void *id) {
    message->version = Ov004_AossHtons(1);
    message->unk2 = 0;
    message->unk4 = 0;
    message->command = Ov004_AossHtons(command);
    message->unk8 = 0;
    message->size = Ov004_AossHtons(size);
    message->flags = Ov004_AossHtons(flags);
    message->checksum = checksum;
    message->type = type;
    Ov004_AossMemcpy(&message->id, id, sizeof(message->id));
}
