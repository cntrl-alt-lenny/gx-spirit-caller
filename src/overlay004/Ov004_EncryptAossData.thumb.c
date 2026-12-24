#pragma thumb on
#include "ov004_aoss.h"

extern u8 gOv004_AossCipherKey[];    /* the cipher's key: the message's 2 bytes, */
extern u8 gOv004_AossCipherSharedKey[];    /* then the shared part */

/* Encrypts the contents of a message with a new random seed. */
int Ov004_EncryptAossData(const u8 *data, u8 *out, int size, s8 *checksum, void *seed,
                          const void *key, int keyLength) {
    AossCipher cipher;
    s16 number;

    checksum[0] = Ov004_GetAossChecksum(data, size);
    cipher.state = Ov004_AossMalloc(size);
    if (cipher.state == 0) {
        return -1;
    }
    number = Ov004_AossRandom();
    Ov004_AossMemcpy(seed, &number, 2);
    Ov004_AossMemcpy(gOv004_AossCipherKey, seed, 2);
    Ov004_AossMemcpy(gOv004_AossCipherSharedKey, key, keyLength);
    Ov004_InitAossCipher(&cipher, gOv004_AossCipherKey, keyLength + 2, size);
    Ov004_RunAossCipher(&cipher, out, data, size);
    Ov004_AossFree(cipher.state);
    return 0;
}
