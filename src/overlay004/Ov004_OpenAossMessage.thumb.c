#pragma thumb on
#include "ov004_aoss.h"

/* Checks a message and decrypts its contents in place. */
int Ov004_OpenAossMessage(AossMessage *message) {
    u16 *cipher = (u16 *)message->data;
    AossId id;
    int result, size;
    void *plain;

    Ov004_AossMemcpy(&id, &message->id, sizeof(id));
    if (Ov004_ScrambleAossId(&id, sizeof(id), gOv004_AossMaker,
                             Ov004_AossStrlen(gOv004_AossMaker)) == -1) {
        Ov004_SetAossError(2);
        return -100;
    }
    result = Ov004_CheckAossSender(Ov004_AossNtohs(message->command), &id);
    if (result != 0) {
        return result;
    }
    if (Ov004_AossNtohs(message->command) == 0x1000) {
        Ov004_AossMemcpy(&gOv004_AossPeerId, &id, sizeof(id));
    }
    if ((Ov004_AossNtohs(message->flags) & 15) == 0) {
        return 0;
    }
    size = Ov004_AossNtohs(cipher[0]);
    plain = Ov004_AossMalloc(size);
    if (plain == 0) {
        Ov004_SetAossError(2);
        return 100;
    }
    if (Ov004_DecryptAossData((u8 *)&cipher[2], plain, size, message->checksum, (u8 *)&cipher[1],
                              &gOv004_AossPeerId, sizeof(gOv004_AossPeerId)) < 0) {
        Ov004_AossFree(plain);
        if (Ov004_GetAossError() == 2) {
            return 100;
        }
        return 200;
    }
    Ov004_AossMemcpy(cipher, plain, size);
    message->size = Ov004_AossHtons(size);
    Ov004_AossFree(plain);
    return 0;
}
