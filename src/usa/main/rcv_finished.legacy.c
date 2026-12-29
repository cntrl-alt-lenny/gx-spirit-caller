/* Checks the peer's Finished message: the MD5 digest, then the SHA-1 digest. Returns the new
 * state. */
#include "../game/network_packets.h"
#include <runtime/string.h>

#include "../game/cps.h"

int rcv_finished(CpsSsl *ssl, u8 *digests) {
    u8 local[CPS_SHA1_SIZE];

    MI_CpuCopyBytes(&ssl->handshakeMd5, &ssl->md5, sizeof(CpsMd5));
    finished_md5((char *)ssl, (char *)local, 1);
    MI_CpuCopyBytes(&ssl->md5, &ssl->handshakeMd5, sizeof(CpsMd5));

    if (memcmp(digests, local, CPS_MD5_SIZE) != 0) {
        ssl->state = CPS_SSL_FAILED;
        return CPS_SSL_FAILED;
    }

    MI_CpuCopyBytes(&ssl->handshakeSha1, &ssl->sha1, sizeof(CpsSha1));
    finished_sha1(ssl, local, 1);
    MI_CpuCopyBytes(&ssl->sha1, &ssl->handshakeSha1, sizeof(CpsSha1));

    if (memcmp(digests + CPS_MD5_SIZE, local, CPS_SHA1_SIZE) != 0) {
        ssl->state = CPS_SSL_FAILED;
        return CPS_SSL_FAILED;
    }

    ssl->state = CPS_SSL_FINISHED;
    return CPS_SSL_FINISHED;
}
