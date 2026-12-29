/* Server: reads a ClientHello in the SSL 2.0 format; it must still offer version 3. Its challenge
 * becomes the client random, right-aligned and zero-filled when shorter than 32 bytes. */
#include <nitro/mi.h>

#include "../game/cps.h"

extern int version_ok(int major, int minor);
extern u16 select_method(void *list, int count, int stride);

void client_hello_v2(CpsSsl *ssl, u8 *p) {
    int specsLength;
    int high;
    int low;
    int idLength;
    int challengeLength;
    int selected;
    u16 suite;
    u8 *challenge;

    if (version_ok(p[0], p[1]) == 0) {
        return;
    }
    high = p[2];
    low = p[3];
    specsLength = (high << 8) + low;
    selected = select_method(p + 8, specsLength / 3, 3);
    suite = (u16)selected;
    if (suite == 0) {
        return;
    }
    ssl->cipherSuite = suite;
    high = p[4];
    low = p[5];
    idLength = (high << 8) + low;
    high = p[6];
    low = p[7];
    challengeLength = (high << 8) + low;
    challenge = p + (specsLength + 8 + idLength);
    ssl->hasSessionId = 0;
    if (challengeLength >= CPS_SSL_RANDOM_SIZE) {
        MI_CpuCopyBytes(challenge, ssl->clientRandom, CPS_SSL_RANDOM_SIZE);
    } else {
        MI_CpuFill8(ssl->clientRandom, 0, CPS_SSL_RANDOM_SIZE - challengeLength);
        MI_CpuCopyBytes(challenge, ssl->clientRandom + CPS_SSL_RANDOM_SIZE - challengeLength,
            challengeLength);
    }
    ssl->state = CPS_SSL_CLIENT_HELLO;
}
