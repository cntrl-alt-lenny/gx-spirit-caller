/* Client: reads the server's certificates, the server's own first, and checks each against its
 * issuer until one is accepted. certificateCallback has the last word on each result. */
#include <nitro/rtc.h>

#include "../game/cps.h"

extern u32 auth_cert(CpsSsl *ssl);
extern int compare_fqdn(char *str, char *pattern);
extern int validate_signature(CpsSsl *ssl, CpsSslPublicKey *key);
extern int cert_item(CpsSsl *ssl, u8 **pp, int depth, int index, int mode);

#define CERT_WRONG_NAME 0x4000 /* the name is not serverName */

void rcv_certificate(CpsSsl *ssl, u8 *p) {
    u8 reason;
    u32 result;
    u32 remaining;
    int index;
    u8 *next;
    int date[3];

    remaining = p[2] + (((p[0] << 8) + p[1]) << 8);
    p += 3;
    ssl->keyOid = -1;
    RTC_GetDate(date);
    result = 0;
    ssl->date = date[2] + (((date[0] + 2000) << 16) + (date[1] << 8));
    ssl->subject[0] = 0;
    ssl->exponentLength = 0;
    ssl->modulusLength = ssl->exponentLength;
    index = 0;
    do {
        u32 size = p[2] + (((p[0] << 8) + p[1]) << 8);

        p += 3;
        ssl->signatureOid = -1;
        ssl->pendingKeyOid = 0;
        ssl->pastDates = 0;
        ssl->dateValid = 0;
        ssl->subject[0] = 0;
        ssl->issuer[0] = 0;
        ssl->commonName[0] = 0;
        remaining -= size + 3;
        ssl->certificate = p;
        ssl->certificateLength = size;
        if (cert_item(ssl, &p, 0, 0, result) != 0 || (u32)ssl->modulusLength < 0x33 ||
            ssl->exponentLength == 0) {
            ssl->state = CPS_SSL_FAILED;
            return;
        }
        result = auth_cert(ssl);
        if (index == 0 && ssl->serverName != 0) {
            if (compare_fqdn(ssl->serverName, ssl->commonName) != 0) {
                result |= CERT_WRONG_NAME;
            }
        }
        reason = result & 0xff;
        if (reason == CPS_CERT_UNKNOWN_CA && remaining != 0) {
            /* the next certificate should be the issuer's */
            next = p + 3;
            ssl->pendingKeyOid = 0;
            if (cert_item(ssl, &next, 0, 0, 2) != 0) {
                ssl->state = CPS_SSL_FAILED;
                return;
            }
            result = (result & ~0xff) | validate_signature(ssl, &ssl->issuerKey);
        }
        if (ssl->certificateCallback != 0) {
            result = ssl->certificateCallback(result, ssl, index);
        }
        index++;
    } while (reason != 0 && result == 0 && remaining != 0 && (result = 1));
    if (result == 0) {
        ssl->state = CPS_SSL_CERTIFICATE;
    } else {
        ssl->state = CPS_SSL_FAILED;
    }
}
