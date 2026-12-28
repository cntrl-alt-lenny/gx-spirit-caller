/* Reads one record from the connection and processes it. A first byte of 0x80 is taken as a
 * ClientHello in the SSL 2.0 format, which only a fresh server accepts. */
#include "../game/cps.h"

extern void client_hello_v2(CpsSsl *ssl, u8 *p);

int parse_record(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    unsigned int length;
    u8 *p;
    u8 *record;

    for (;;) {
        p = CPSi_TcpReadRaw((int *)&length, socket);
        if (length == 0) {
            ssl->state = CPS_SSL_FAILED;
            return CPS_SSL_FAILED;
        }
        if (length >= SSL_RECORD_HEADER_SIZE) {
            break;
        }
    }
    if (p[0] == 0x80) {
        if (ssl->isServer == 0) {
            goto fail;
        }
        if (ssl->state != CPS_SSL_NONE) {
            goto fail;
        }
        length = p[1];
        CPSi_SocConsumeRaw(2, socket);
        record = gCpsAlloc(length);
        if (record == NULL) {
            ssl->state = CPS_SSL_FAILED;
            return CPS_SSL_FAILED;
        }
        if (tcp_read_raw_nbytes(record, length, socket) == 0 && record[0] == SSL_CLIENT_HELLO) {
            client_hello_v2(ssl, record + 1);
        } else {
            ssl->state = CPS_SSL_FAILED;
        }
        update_digest((char *)ssl, record, length);
        gCpsFree(record);
        goto done;
    fail:
        ssl->state = CPS_SSL_FAILED;
        goto done;
    } else {
        length = (p[3] << 8) + p[4] + SSL_RECORD_HEADER_SIZE;
        if (length > 0x4805) {
            ssl->state = CPS_SSL_FAILED;
            return CPS_SSL_FAILED;
        }
        record = gCpsAlloc(length);
        if (record == NULL) {
            ssl->state = CPS_SSL_FAILED;
            return CPS_SSL_FAILED;
        }
        if (tcp_read_raw_nbytes(record, length, socket) != 0) {
            gCpsFree(record);
            ssl->state = CPS_SSL_FAILED;
            return CPS_SSL_FAILED;
        }
        parse_record_in_buf(ssl, record);
    }
done:
    return ssl->state;
}
