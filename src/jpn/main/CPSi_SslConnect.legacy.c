/* Connects TCP if needed and runs the client's handshake. Returns 0 on success, 1 on failure. */
#include <nitro/cps_hash.h>

#include "../game/cps.h"

extern int ssl_connect_try(CpsSocket *socket);

int CPSi_SslConnect(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;

    if (socket->state != CPS_STATE_ESTABLISHED) {
        if (CPSi_TcpConnectRaw(socket) != 0) {
            return 1;
        }
    }
    ssl->state = CPS_SSL_NONE;
    ssl->readMacSecret = NULL;
    {
        CpsSha1 *sha1 = &ssl->handshakeSha1;

        ssl->isServer = 0;
        CPSi_sha1_init(sha1);
    }
    CPSi_md5_init(&ssl->handshakeMd5);
    return ssl_connect_try(socket);
}
