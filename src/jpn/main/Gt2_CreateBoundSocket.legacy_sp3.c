#include <runtime/string.h>

#include "../game/datagrams.h"

extern void Gt2_FreeConnectionElement(void *item);  /* frees the connection that a list item points to */

static inline void ClearAddress(int value, void *address) {
    int *words = address;

    words[0] = value;
    words[1] = value;
}

/* Opens a socket for connections at `endpoint`, "address:port". A buffer size of 0 stands for
 * GT2_DEFAULT_BUFFER_SIZE. Returns GT2_... */
int Gt2_CreateBoundSocket(Gt2Socket **out, char *endpoint, int sendBufferSize,
                          int receiveBufferSize, Gt2SocketErrorCallback failed) {
    Gt2Socket *s;
    unsigned short port;
    SocketAddress bound;
    int address;
    int length;

    Gs_DoNothing();
    if (receiveBufferSize == 0) {
        receiveBufferSize = GT2_DEFAULT_BUFFER_SIZE;
    }
    if (sendBufferSize == 0) {
        sendBufferSize = GT2_DEFAULT_BUFFER_SIZE;
    }
    if (Gt2_ParseEndpoint(endpoint, &address, &port) == 0) {
        return GT2_BAD_ADDRESS;
    }
    s = GsMem_Alloc(sizeof(Gt2Socket));
    if (s == 0) {
        return GT2_OUT_OF_MEMORY;
    }
    memset(s, 0, sizeof(Gt2Socket));
    s->handle = -1;
    s->receiveBufferSize = receiveBufferSize;
    s->sendBufferSize = sendBufferSize;
    s->failed = failed;
    s->connections = GsHash_CreateTable(sizeof(Gt2Connection *), 32, 2, Gt2_HashEndpoint,
                                        Gt2_CompareEndpoints, 0);
    if (s->connections == 0) {
        GsMem_Free(s);
        return GT2_OUT_OF_MEMORY;
    }
    s->closedConnections = DArray_CreateArray(sizeof(Gt2Connection *), 4,
                                              Gt2_FreeConnectionElement);
    if (s->closedConnections == 0) {
        GsHash_FreeTable(s->connections);
        GsMem_Free(s);
        return GT2_OUT_OF_MEMORY;
    }
    s->handle = Gs_OpenSocket(ADDRESS_FAMILY_IPV4, SOCKET_TYPE_DATAGRAM, 0);
    if (s->handle == -1) {
        GsHash_FreeTable(s->connections);
        DArray_FreeArray(s->closedConnections);
        GsMem_Free(s);
        return GT2_NETWORK_ERROR;
    }
    ClearAddress(0, &bound);
    bound.family = ADDRESS_FAMILY_IPV4;
    bound.address = address;
    bound.port = SWAP_BYTES_16(port);
    if (Gs_BindSocket(s->handle, &bound, sizeof(bound)) == -1) {
        Gs_CloseSocket(s->handle);
        GsHash_FreeTable(s->connections);
        DArray_FreeArray(s->closedConnections);
        GsMem_Free(s);
        return GT2_NETWORK_ERROR;
    }
    length = sizeof(bound);
    Gs_GetSocketAddress(s->handle, (unsigned char *)&bound, &length);
    s->address = bound.address;
    s->port = SWAP_BYTES_16(bound.port);
    *out = s;
    return GT2_SUCCESS;
}
