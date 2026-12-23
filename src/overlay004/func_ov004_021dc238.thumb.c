#pragma thumb on
#include "ov004_aoss.h"
/* Decrypts the contents of a message and compares their checksum. */
extern u8 data_ov004_0229164c[];    /* the cipher's key: the message's 2 bytes, */
extern u8 data_ov004_0229164e[];    /* then the shared part */
int func_ov004_021dc238(const u8 *data, u8 *out, int size, int checksum, const u8 *seed, const void *key, int keyLength) {
    AossCipher cipher;
    int sum;
    cipher.state = func_ov004_021de250(size);
    if (cipher.state == 0) {
        func_ov004_021dd590(2);
        return -1;
    }
    func_ov004_021dbe68(data_ov004_0229164c, seed, 2);
    func_ov004_021dbe68(data_ov004_0229164e, key, keyLength);
    func_ov004_021dc1cc(&cipher, data_ov004_0229164c, keyLength + 2, size);
    func_ov004_021dc19c(&cipher, out, data, size);
    sum = func_ov004_021dc128(out, size);
    if (sum != checksum) {
        func_ov004_021dd590(18);
        func_ov004_021de23c(cipher.state);
        return -1;
    }
    func_ov004_021de23c(cipher.state);
    return 0;
}
