#pragma thumb on
#include "ov004_aoss.h"
/* Decrypts the contents of a message and compares their checksum. */
extern u8 data_ov004_022913ec[];    /* the cipher's key: the message's 2 bytes, */
extern u8 data_ov004_022913ee[];    /* then the shared part */
int func_ov004_021dc024(const u8 *data, u8 *out, int size, int checksum, const u8 *seed, const void *key, int keyLength) {
    AossCipher cipher;
    int sum;
    cipher.state = func_ov004_021de03c(size);
    if (cipher.state == 0) {
        func_ov004_021dd37c(2);
        return -1;
    }
    func_ov004_021dbc54(data_ov004_022913ec, seed, 2);
    func_ov004_021dbc54(data_ov004_022913ee, key, keyLength);
    func_ov004_021dbfb8(&cipher, data_ov004_022913ec, keyLength + 2, size);
    func_ov004_021dbf88(&cipher, out, data, size);
    sum = func_ov004_021dbf14(out, size);
    if (sum != checksum) {
        func_ov004_021dd37c(18);
        func_ov004_021de028(cipher.state);
        return -1;
    }
    func_ov004_021de028(cipher.state);
    return 0;
}
