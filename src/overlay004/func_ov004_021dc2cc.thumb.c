#pragma thumb on
#include "ov004_aoss.h"
/* Encrypts the contents of a message with a new random seed. */
extern u8 data_ov004_0229164c[];    /* the cipher's key: the message's 2 bytes, */
extern u8 data_ov004_0229164e[];    /* then the shared part */
int func_ov004_021dc2cc(const u8 *data, u8 *out, int size, s8 *checksum, void *seed, const void *key, int keyLength) {
    AossCipher cipher;
    s16 number;
    checksum[0] = func_ov004_021dc128(data, size);
    cipher.state = func_ov004_021de250(size);
    if (cipher.state == 0) return -1;
    number = func_ov004_021dbc8c();
    func_ov004_021dbe68(seed, &number, 2);
    func_ov004_021dbe68(data_ov004_0229164c, seed, 2);
    func_ov004_021dbe68(data_ov004_0229164e, key, keyLength);
    func_ov004_021dc1cc(&cipher, data_ov004_0229164c, keyLength + 2, size);
    func_ov004_021dc19c(&cipher, out, data, size);
    func_ov004_021de23c(cipher.state);
    return 0;
}
