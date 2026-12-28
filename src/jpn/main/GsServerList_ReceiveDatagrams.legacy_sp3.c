#include "../game/server_browser.h"

#define DATAGRAM_SIZE 0x5dc
#define LOCAL_LIST_MILLISECONDS 2000

/* The update of a list in GS_LIST_LOCAL: a datagram from a new address and port adds a
 * server. */
int GsServerList_ReceiveDatagrams(GsServerList *list) {
    char datagram[DATAGRAM_SIZE];
    GsSockAddr from;
    int fromLen = sizeof(from);
    GsServer *server;

    if (Gs_IsSocketReadable(list->socket) != 0) {
        unsigned char *peer = (unsigned char *)&from;
        int *peerLen = &fromLen;
        char *buffer = datagram;

        do {
            if (Gs_ReceiveDatagram(list->socket, buffer, DATAGRAM_SIZE - 1, 0, peer, peerLen) != -1) {
                if (GsServerList_FindEndpoint(list, from.address, from.port) == -1) {
                    server = GsServer_CreateRecord(list, from.address, from.port);
                    if (GsServer_IsNull(server) != 0) {
                        return GS_LIST_MEMORY_ERROR;
                    }
                    GsServer_SetListFlags(server, GS_ENTRY_QUERYABLE | GS_ENTRY_PORT);
                    GsServerList_AddServer(list, server);
                }
            }
        } while (Gs_IsSocketReadable(list->socket) != 0);
    }
    if ((unsigned int)(Gs_GetMilliseconds() - list->localStartTime) > LOCAL_LIST_MILLISECONDS) {
        Gs_CloseSocket(list->socket);
        list->socket = -1;
        list->state = GS_LIST_DISCONNECTED;
        list->callback(list, GS_LIST_EVENT_COMPLETE, gGsNoServer, list->arg);
    }
    return GS_LIST_OK;
}
