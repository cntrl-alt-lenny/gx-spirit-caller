/* Client: makes the premaster secret, sends it encrypted with the server's RSA public key and adds
 * the message to the handshake digests. */
#include "../game/cps.h"

extern void set_random(unsigned char *dst, int len);
extern void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity);
extern int enter_computebound(void);
extern void exit_computebound(int id);
extern void CPSi_big_power(unsigned short *out, unsigned short *base, unsigned short *exp, int n,
    unsigned short *mod);

void send_client_key_exchange(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    u16 *result;
    u16 *exponent;
    u16 *modulus;
    int i;
    u16 *message;
    int digits;
    int priority;
    u8 *packet, *p;
    u8 *block;
    int size;

    /* The premaster secret: the version, 3.0, then random bytes. */
    ssl->masterSecret[0] = 3;
    ssl->masterSecret[1] = 0;
    set_random(ssl->masterSecret + 2, CPS_SSL_SECRET_SIZE - 2);
    size = ssl->modulusLength;
    digits = (size * 2) / 2;
    block = gCpsAlloc(size);
    if (block == 0) {
        ssl->state = CPS_SSL_FAILED;
        return;
    }
    /* Padded to the size of the modulus: 0, 2, random bytes that are not 0, 0, the secret. */
    block[0] = 0;
    block[1] = 2;
    set_random(block + 2, size - (CPS_SSL_SECRET_SIZE + 3));
    block[size - (CPS_SSL_SECRET_SIZE + 1)] = 0;
    MI_CpuCopyBytes(ssl->masterSecret, block + size - CPS_SSL_SECRET_SIZE, CPS_SSL_SECRET_SIZE);
    /* Four long numbers of `digits` 16-bit digits. */
    result = gCpsAlloc(digits * 8);
    if (result == 0) {
        gCpsFree(block);
        ssl->state = CPS_SSL_FAILED;
        return;
    }
    message = result + digits;
    exponent = message + digits;
    modulus = exponent + digits;
    CPSi_big_from_char(message, block, size, digits);
    CPSi_big_from_char(exponent, ssl->exponent, ssl->exponentLength, digits);
    CPSi_big_from_char(modulus, ssl->modulus, size, digits);
    priority = enter_computebound();
    CPSi_big_power(result, message, exponent, digits, modulus);
    exit_computebound(priority);
    packet = gCpsAlloc(size + 0x49);
    if (packet == 0) {
        gCpsFree(block);
        gCpsFree(result);
        ssl->state = CPS_SSL_FAILED;
        return;
    }
    /* Record header, then handshake header. */
    packet[0] = SSL_HANDSHAKE;
    packet[1] = 3;
    packet[2] = 0;
    packet[3] = (size + SSL_HANDSHAKE_HEADER_SIZE) >> 8;
    packet[4] = size + SSL_HANDSHAKE_HEADER_SIZE;
    packet[5] = SSL_CLIENT_KEY_EXCHANGE;
    packet[6] = size >> 16;
    packet[7] = size >> 8;
    packet[8] = size;
    /* The result, most significant byte first. */
    p = packet + SSL_RECORD_HEADER_SIZE + SSL_HANDSHAKE_HEADER_SIZE;
    if (size & 1) {
        *p++ = result[size / 2];
    }
    for (i = size / 2 - 1; i >= 0; i--) {
        *p++ = result[i] >> 8;
        *p++ = result[i];
    }
    CPSi_TcpWrite2Raw(packet, size + SSL_RECORD_HEADER_SIZE + SSL_HANDSHAKE_HEADER_SIZE, 0, 0,
                      socket);
    update_digest((char *)ssl, packet + SSL_RECORD_HEADER_SIZE, size + SSL_HANDSHAKE_HEADER_SIZE);
    gCpsFree(packet);
    gCpsFree(result);
    gCpsFree(block);
}
