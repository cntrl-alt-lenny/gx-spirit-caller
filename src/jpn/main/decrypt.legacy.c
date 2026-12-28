#include "../game/cps.h"

extern void CPSi_rc4_crypt(CpsRc4 *ctx, u8 *data, int length);

int decrypt(CpsSsl *ssl, u8 *data, int length) {
    CPSi_rc4_crypt(&ssl->readCipher, data, length);
    return length;
}
