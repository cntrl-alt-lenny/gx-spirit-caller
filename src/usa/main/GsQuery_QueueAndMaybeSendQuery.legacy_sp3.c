#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

extern char gGsQueryBasicInfoRequest[];    /* "\basic\\info\" */
extern char gGsQueryStatusRequest[];    /* "\status\" */

/* Counts the server as active, then sends the query that its state asks for; with GS_SERVER_UNK20
 * nothing is sent. */
void GsQuery_QueueAndMaybeSendQuery(GsQueryEngine *engine, GsServer *server) {
    unsigned char packet[260];
    GsSockAddr to;
    int i;
    int len;

    GsQuery_AppendServer(&engine->active, server);
    server->ping = Gs_GetMilliseconds();
    to.family = 2;
    if (server->state & GS_SERVER_UNK20) {
        return;
    }
    if (engine->protocol == 1) {
        /* fe fd 00, four bytes of our own, then the keys wanted */
        packet[0] = 0xfe;
        packet[1] = 0xfd;
        packet[2] = 0;
        __memcpy(packet + 3, &server->ping, 4);
        if (server->state & GS_SERVER_BASIC_PENDING) {
            packet[7] = engine->numRequestedKeys;
            for (i = 0; i < engine->numRequestedKeys; i++) {
                packet[i + 8] = engine->requestedKeys[i];
            }
            packet[engine->numRequestedKeys + 8] = 0;
            packet[engine->numRequestedKeys + 9] = 0;
            len = engine->numRequestedKeys + 10;
        } else {
            packet[7] = 0xff;
            packet[8] = 0xff;
            packet[9] = 0xff;
            len = 10;
        }
    } else if (server->state & GS_SERVER_BASIC_PENDING) {
        __memcpy(packet, gGsQueryBasicInfoRequest, 13);
        len = 13;
    } else {
        __memcpy(packet, gGsQueryStatusRequest, 8);
        len = 8;
    }
    if (server->address == engine->publicAddress
        && (server->listFlags & GS_ENTRY_PRIVATE_ADDRESS)) {
        to.address = server->privateAddress;
        to.port = server->privatePort;
    } else {
        to.address = server->address;
        to.port = server->port;
    }
    Gs_SendDatagram(engine->socket, packet, len, 0, &to, sizeof(to));
}
