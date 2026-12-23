#pragma thumb on
#include "ov004_aoss.h"
/* Checks a message and decrypts its contents in place. */
int func_ov004_021dcb50(AossMessage *message) {
    u16 *cipher = (u16 *)message->data;
    AossId id;
    int result, size;
    void *plain;
    func_ov004_021dbc54(&id, &message->id, 8);
    if (func_ov004_021dbe0c(&id, 8, data_ov004_0220a098, func_ov004_021dbaf4(data_ov004_0220a098)) == -1) {
        func_ov004_021dd37c(2);
        return -100;
    }
    result = func_ov004_021dcb08(func_ov004_021dbb08(message->command), &id);
    if (result != 0) return result;
    if (func_ov004_021dbb08(message->command) == 0x1000)
        func_ov004_021dbc54(&data_ov004_022913bc, &id, 8);
    if ((func_ov004_021dbb08(message->flags) & 15) == 0)
        return 0;
    size = func_ov004_021dbb08(cipher[0]);
    plain = func_ov004_021de03c(size);
    if (plain == 0) {
        func_ov004_021dd37c(2);
        return 100;
    }
    if (func_ov004_021dc024((u8 *)&cipher[2], plain, size, message->checksum, (u8 *)&cipher[1], &data_ov004_022913bc, 8) < 0) {
        func_ov004_021de028(plain);
        if (func_ov004_021dd370() == 2) return 100;
        return 200;
    }
    func_ov004_021dbc54(cipher, plain, size);
    message->size = func_ov004_021dbb58(size);
    func_ov004_021de028(plain);
    return 0;
}
