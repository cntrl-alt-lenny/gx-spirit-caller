/* Sends ServerHello and, for a new session, Certificate (if we have one) and ServerHelloDone, all
 * in one record. Returns ssl->resumed; 1 also without memory. */
#include "../game/cps.h"

extern u32 gCpsSslSessionIdCounter; /* counts the session IDs we have made */
extern int date2sec(void);
extern void set_random(u8 *dst, int len);

int send_server_hello(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    u8 *buf;
    u8 *p;
    int len;
    CpsSslCertificate *certificate = ssl->serverCertificate;
    int size = certificate ? certificate->length : 0;
    unsigned int time = date2sec();

    ssl->serverRandom[0] = time >> 24;
    ssl->serverRandom[1] = time >> 16;
    ssl->serverRandom[2] = time >> 8;
    ssl->serverRandom[3] = time;
    set_random(ssl->serverRandom + 4, CPS_SSL_RANDOM_SIZE - 4);
    buf = gCpsAlloc(size + 0x9d);
    if (!buf) {
        ssl->state = CPS_SSL_FAILED;
        return 1;
    }
    p = buf + SSL_RECORD_HEADER_SIZE;
    *p++ = SSL_SERVER_HELLO;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x46; /* length */
    *p++ = 3;    /* version 3.0 */
    *p++ = 0;
    MI_CpuCopyBytes(ssl->serverRandom, p, CPS_SSL_RANDOM_SIZE);
    p += CPS_SSL_RANDOM_SIZE;
    *p++ = CPS_SSL_SESSION_ID_SIZE;
    if (ssl->hasSessionId) {
        MI_CpuCopyBytes(ssl->at74.sessionId, p, CPS_SSL_SESSION_ID_SIZE);
        ssl->resumed = 1;
        p += CPS_SSL_SESSION_ID_SIZE;
    } else {
        /* a new ID: 28 random bytes and the counter */
        set_random(p, 0x1c);
        unsigned int counter = gCpsSslSessionIdCounter;

        p += 0x1c;
        *p++ = counter >> 24;
        *p++ = counter >> 16;
        *p++ = counter >> 8;
        *p++ = counter;
        MI_CpuCopyBytes(p - CPS_SSL_SESSION_ID_SIZE, ssl->at74.sessionId, CPS_SSL_SESSION_ID_SIZE);
        gCpsSslSessionIdCounter++;
        ssl->resumed = 0;
    }
    *p++ = ssl->cipherSuite >> 8;
    *p++ = ssl->cipherSuite;
    *p++ = 0; /* no compression */
    if (!ssl->resumed) {
        if (size) {
            int n;

            *p++ = SSL_CERTIFICATE;
            n = size + 6;
            *p++ = n >> 16;
            *p++ = n >> 8;
            *p++ = n;
            n = size + 3;
            *p++ = n >> 16;
            *p++ = n >> 8;
            *p++ = n;
            *p++ = size >> 16;
            *p++ = size >> 8;
            *p++ = size;
            MI_CpuCopyBytes(certificate->data, p, size);
            p += size;
        }
        *p++ = SSL_SERVER_HELLO_DONE;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
    }
    len = p - buf - SSL_RECORD_HEADER_SIZE;
    buf[0] = SSL_HANDSHAKE;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = len >> 8;
    buf[4] = len;
    update_digest((char *)ssl, buf + SSL_RECORD_HEADER_SIZE, len);
    CPSi_TcpWrite2Raw(buf, len + SSL_RECORD_HEADER_SIZE, NULL, 0, socket);
    gCpsFree(buf);
    return ssl->resumed;
}
