#include "../game/buddy_service.h"
#include "../game/secure_session.h"
#include <nitro/cps_hash.h>
#include "../game/cps.h"

#define CPS_SSL_RANDOMS_OFFSET 0x34 /* CpsSsl.clientRandom and serverRandom */

void create_ms_sub(void *output, char *label, char *context) {
    u8 digest[CPS_SHA1_SIZE];
    void *sha1;
    void *md5;

    sha1 = &((CpsSsl *)context)->sha1;
    CPSi_sha1_init(sha1);
    CPSi_sha1_calc(sha1, label, Runtime_GetStringLength(label));
    CPSi_sha1_calc(sha1, ((CpsSsl *)context)->masterSecret, CPS_SSL_SECRET_SIZE);
    CPSi_sha1_calc(sha1, context + CPS_SSL_RANDOMS_OFFSET, 2 * CPS_SSL_RANDOM_SIZE);
    CPSi_sha1_result(sha1, digest);

    md5 = &((CpsSsl *)context)->md5;
    CPSi_md5_init(md5);
    CPSi_md5_calc(md5, ((CpsSsl *)context)->masterSecret, CPS_SSL_SECRET_SIZE);
    CPSi_md5_calc(md5, digest, sizeof(digest));
    CPSi_md5_result(md5, output);
}
