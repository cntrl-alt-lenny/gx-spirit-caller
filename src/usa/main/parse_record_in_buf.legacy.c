/* Processes a complete record, decrypting it once the peer has changed cipher. Application data
 * stays in the buffer for CPSi_SslRead; every other record is freed. */
#include <nitro/mi.h>

#include "../game/cps.h"

extern int rcv_finished(CpsSsl *ssl, u8 *digests);
extern void rcv_client_key_exchange(CpsSsl *ssl, u8 *secret);
extern void client_hello(CpsSsl *ssl, u8 *p);
extern void rcv_server_hello(u8 *ssl, u8 *p);
extern void rcv_certificate(CpsSsl *ssl, u8 *p);

void parse_record_in_buf(CpsSsl *ssl, u8 *record) {
    u8 *p;
    u32 type;
    u32 length;
    u32 size;

    if (ssl->state == CPS_SSL_FAILED) {
        gCpsFree(record);
        return;
    }
    length = (record[3] << 8) + record[4] + SSL_RECORD_HEADER_SIZE;
    type = record[0];
    /* CPS_SSL_CHANGE_CIPHER or CPS_SSL_ESTABLISHED; a longer alert is encrypted too */
    if (((u8)(ssl->state + 0xf9) <= 1 && type != SSL_ALERT) ||
        (type == SSL_ALERT && length > SSL_RECORD_HEADER_SIZE + 2)) {
        length = make_plaintext(ssl, record);
    }
    p = record + SSL_RECORD_HEADER_SIZE;
    length -= SSL_RECORD_HEADER_SIZE;
    switch (type) {
    case SSL_CHANGE_CIPHER_SPEC:
        if (ssl->readMacSecret == NULL) {
            ssl->state = CPS_SSL_FAILED;
        } else {
            MI_CpuFill8(ssl->readSequence, 0, sizeof(ssl->readSequence));
            ssl->state = CPS_SSL_CHANGE_CIPHER;
        }
        break;
    case SSL_ALERT:
        if (p[0] == 2) { /* fatal */
            ssl->state = CPS_SSL_FAILED;
        }
        break;
    case SSL_HANDSHAKE:
        do {
            int message = p[0];

            size = (p[1] << 16) + (p[2] << 8) + p[3];
            p += SSL_HANDSHAKE_HEADER_SIZE;
            switch (message) {
            case SSL_CLIENT_HELLO:
                if (ssl->isServer != 0 && ssl->state == CPS_SSL_NONE) {
                    client_hello(ssl, p);
                }
                break;
            case SSL_CLIENT_KEY_EXCHANGE:
                rcv_client_key_exchange(ssl, p);
                break;
            case SSL_SERVER_HELLO:
                rcv_server_hello((u8 *)ssl, p);
                break;
            case SSL_CERTIFICATE:
                rcv_certificate(ssl, p);
                break;
            case SSL_SERVER_HELLO_DONE:
                ssl->state = CPS_SSL_SERVER_HELLO_DONE;
                break;
            case SSL_FINISHED:
                rcv_finished(ssl, p);
                break;
            default:
                ssl->state = CPS_SSL_FAILED;
                break;
            }
            update_digest((char *)ssl, p - SSL_HANDSHAKE_HEADER_SIZE,
                size + SSL_HANDSHAKE_HEADER_SIZE);
            p += size;
            length -= size + SSL_HANDSHAKE_HEADER_SIZE;
        } while (length != 0 && ssl->state != CPS_SSL_FAILED);
        break;
    case SSL_APPLICATION_DATA:
        ssl->record = record;
        ssl->recordPosition = SSL_RECORD_HEADER_SIZE;
        ssl->recordLength = length + SSL_RECORD_HEADER_SIZE;
        ssl->hasData = 1;
        return;
    default:
        ssl->state = CPS_SSL_FAILED;
        break;
    }
    gCpsFree(record);
}
