#pragma thumb on
#include "ov004_aoss.h"
/* Encrypts the contents of a message with a new random seed. */
extern u8 data_ov004_022913ec[];    /* the cipher's key: the message's 2 bytes, */
extern u8 data_ov004_022913ee[];    /* then the shared part */
int func_ov004_021dc0b8(const u8 *data, u8 *out, int size, s8 *checksum, void *seed, const void *key, int keyLength) {
    AossCipher cipher;
    s16 number;
    checksum[0] = func_ov004_021dbf14(data, size);
    cipher.state = func_ov004_021de03c(size);
    if (cipher.state == 0) return -1;
    number = func_ov004_021dba78();
    func_ov004_021dbc54(seed, &number, 2);
    func_ov004_021dbc54(data_ov004_022913ec, seed, 2);
    func_ov004_021dbc54(data_ov004_022913ee, key, keyLength);
    func_ov004_021dbfb8(&cipher, data_ov004_022913ec, keyLength + 2, size);
    func_ov004_021dbf88(&cipher, out, data, size);
    func_ov004_021de028(cipher.state);
    return 0;
}
