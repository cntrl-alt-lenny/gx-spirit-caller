#pragma thumb on
#include "ov004_aoss.h"

extern u8 gOv004_AossCipherKey[];    /* the cipher's key: the message's 2 bytes, */
extern u8 gOv004_AossCipherSharedKey[];    /* then the shared part */

/* Decrypts the contents of a message and compares their checksum. */
int Ov004_DecryptAossData(const u8 *data, u8 *out, int size, int checksum, const u8 *seed,
                          const void *key, int keyLength) {
    AossCipher cipher;
    int sum;

    cipher.state = Ov004_AossMalloc(size);
    if (cipher.state == 0) {
        Ov004_SetAossError(2);
        return -1;
    }
    Ov004_AossMemcpy(gOv004_AossCipherKey, seed, 2);
    Ov004_AossMemcpy(gOv004_AossCipherSharedKey, key, keyLength);
    Ov004_InitAossCipher(&cipher, gOv004_AossCipherKey, keyLength + 2, size);
    Ov004_RunAossCipher(&cipher, out, data, size);
    sum = Ov004_GetAossChecksum(out, size);
    if (sum != checksum) {
        Ov004_SetAossError(18);
        Ov004_AossFree(cipher.state);
        return -1;
    }
    Ov004_AossFree(cipher.state);
    return 0;
}
