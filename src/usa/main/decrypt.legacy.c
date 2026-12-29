#include "../game/secure_session.h"
#include "../game/cps.h"

int decrypt(CpsSsl *ssl, u8 *data, int length) {
    CPSi_rc4_crypt(&ssl->readCipher, data, length);
    return length;
}
