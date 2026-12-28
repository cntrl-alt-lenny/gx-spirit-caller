#pragma thumb on
#include "ov004_aoss.h"

/* Puts the contents into a message, encrypted behind a header of 4 bytes or as
 * they are. */
void Ov004_PackAossData(int encrypt, void *out, const void *data, s16 *size, s16 *flags,
                        s8 *checksum) {
    if (encrypt == 1) {
        u16 *cipher = out;
        *flags = 1;
        Ov004_EncryptAossData(data, (u8 *)&cipher[2], *size, checksum, &cipher[1],
                              &gOv004_AossPeerId, sizeof(gOv004_AossPeerId));
        cipher[0] = Ov004_AossHtons(*size);
        *size += 4;
    } else {
        Ov004_AossMemcpy(out, data, *size);
    }
}
