#pragma thumb on
#include "ov004_aoss.h"
/* Checks a message and decrypts its contents in place. */
int func_ov004_021dcd64(AossMessage *message) {
    u16 *cipher = (u16 *)message->data;
    AossId id;
    int result, size;
    void *plain;
    func_ov004_021dbe68(&id, &message->id, 8);
    if (func_ov004_021dc020(&id, 8, data_ov004_0220a2f8, func_ov004_021dbd08(data_ov004_0220a2f8)) == -1) {
        func_ov004_021dd590(2);
        return -100;
    }
    result = func_ov004_021dcd1c(func_ov004_021dbd1c(message->command), &id);
    if (result != 0) return result;
    if (func_ov004_021dbd1c(message->command) == 0x1000)
        func_ov004_021dbe68(&data_ov004_0229161c, &id, 8);
    if ((func_ov004_021dbd1c(message->flags) & 15) == 0)
        return 0;
    size = func_ov004_021dbd1c(cipher[0]);
    plain = func_ov004_021de250(size);
    if (plain == 0) {
        func_ov004_021dd590(2);
        return 100;
    }
    if (func_ov004_021dc238((u8 *)&cipher[2], plain, size, message->checksum, (u8 *)&cipher[1], &data_ov004_0229161c, 8) < 0) {
        func_ov004_021de23c(plain);
        if (func_ov004_021dd584() == 2) return 100;
        return 200;
    }
    func_ov004_021dbe68(cipher, plain, size);
    message->size = func_ov004_021dbd6c(size);
    func_ov004_021de23c(plain);
    return 0;
}
