/* The SHA-1 half of a Finished message. The label names its sender: us when `fromPeer` is 0, the
 * peer when it is 1. Uses up the handshake digest. */
#include <nitro/cps_hash.h>
#include <nitro/mi.h>

#include "../game/cps.h"

extern char gSslServerFinishedLabel[]; /* "SRVR" */
extern char gSslClientSenderTag[]; /* "CLNT" */

void finished_sha1(CpsSsl *ssl, u8 *digest, int fromPeer) {
    u8 pad[0x28];
    u8 isServer = ssl->isServer;
    CpsSha1 *sha1 = &ssl->handshakeSha1;

    if ((isServer ^ fromPeer) != 0) {
        CPSi_sha1_calc(sha1, gSslServerFinishedLabel, 4);
    } else {
        CPSi_sha1_calc(sha1, gSslClientSenderTag, 4);
    }
    CPSi_sha1_calc(sha1, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
    MI_CpuFill8(pad, 0x36, 0x28);
    CPSi_sha1_calc(sha1, pad, 0x28);
    CPSi_sha1_result(sha1, digest);
    CPSi_sha1_init(sha1);
    CPSi_sha1_calc(sha1, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
    MI_CpuFill8(pad, 0x5c, 0x28);
    CPSi_sha1_calc(sha1, pad, 0x28);
    CPSi_sha1_calc(sha1, digest, CPS_SHA1_SIZE);
    CPSi_sha1_result(sha1, digest);
}
