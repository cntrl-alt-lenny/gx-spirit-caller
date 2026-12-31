/* CPSi_SslListen: connection thread. Reset the receive state, wait for a
 * connection, serve it, then start again with the original port and address.
 * The epilogue after the endless loop (0x02074d64) is unreachable. */
#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include <nitro/cps_hash.h>

#include "../game/cps.h"

void CPSi_SslListen(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;

    for (;;) {
        CPSi_TcpListenRaw(socket);
        ssl->state = CPS_SSL_NONE;
        ssl->readMacSecret = 0;
        ssl->isServer = 1;
        CPSi_sha1_init(&ssl->handshakeSha1);
        CPSi_md5_init(&ssl->handshakeMd5);
        if (ssl_listen_try(socket) == 0) {
            ssl->state = CPS_SSL_ESTABLISHED;
            return;
        }
        CPSi_TcpShutdownRaw(socket);
        socket->remotePort = socket->setRemotePort;
        socket->remoteAddress = socket->setRemoteAddress;
    }
}
