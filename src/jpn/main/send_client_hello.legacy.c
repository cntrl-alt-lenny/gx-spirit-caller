/* Sends ClientHello, offering the cached session of this server when there is one. Without
 * memory the state becomes CPS_SSL_FAILED. */
#include "../game/cps.h"

extern int date2sec(void);
extern void set_random(u8 *dst, int len);
extern void find_session_from_IP(CpsSsl *ssl, u32 address, int port);

void send_client_hello(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    u8 *buf = gCpsAlloc(0x98);
    u8 *p;
    unsigned int time;
    unsigned int i;
    int len;
    int n;

    if (buf == NULL) {
        ssl->state = CPS_SSL_FAILED;
        return;
    }
    p = buf + SSL_RECORD_HEADER_SIZE + SSL_HANDSHAKE_HEADER_SIZE;
    p[0] = 3; /* version 3.0 */
    p[1] = 0;
    time = date2sec();
    ssl->clientRandom[0] = time >> 24;
    ssl->clientRandom[1] = time >> 16;
    ssl->clientRandom[2] = time >> 8;
    ssl->clientRandom[3] = time;
    set_random(ssl->clientRandom + 4, CPS_SSL_RANDOM_SIZE - 4);
    MI_CpuCopyBytes(ssl->clientRandom, p + 2, CPS_SSL_RANDOM_SIZE);
    find_session_from_IP(ssl, socket->remoteAddress, socket->remotePort);
    /* p + 0x22 is the length byte of the session ID, which follows it */
    if (ssl->hasSessionId == 0) {
        p[0x22] = 0;
        p += 0x23;
    } else {
        p[0x22] = CPS_SSL_SESSION_ID_SIZE;
        MI_CpuCopyBytes(ssl->at74.sessionId, p + 0x23, CPS_SSL_SESSION_ID_SIZE);
        p += 0x23 + CPS_SSL_SESSION_ID_SIZE;
    }
    *p++ = 0;
    *p++ = 4; /* bytes of cipher suites */
    for (i = 0; i < 2; i++) {
        *p++ = gSslCipherSuites[i] >> 8;
        *p++ = gSslCipherSuites[i];
    }
    *p++ = 1; /* one compression method: none */
    *p++ = 0;
    len = p - buf - SSL_RECORD_HEADER_SIZE;
    n = len - SSL_HANDSHAKE_HEADER_SIZE;
    buf[0] = SSL_HANDSHAKE;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = len >> 8;
    buf[4] = len;
    buf[5] = SSL_CLIENT_HELLO;
    buf[6] = n >> 16;
    buf[7] = n >> 8;
    buf[8] = n;
    CPSi_TcpWrite2Raw(buf, len + SSL_RECORD_HEADER_SIZE, NULL, 0, socket);
    update_digest((char *)ssl, buf + SSL_RECORD_HEADER_SIZE, len);
    gCpsFree(buf);
}
