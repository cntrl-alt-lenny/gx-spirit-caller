#include "../game/gs_availability.h"
#include "../game/nat_session.h"
#include "../game/datagrams.h"

extern GsNatNegotiation *GsNat_AddNegotiation(void);

int GsNat_StartNegotiation(int gameSocket, int cookie, int clientIndex, int progress,
    int completed, int user) {
    GsNatNegotiation *s;

    if (gGsServiceStatus != 1) {
        return 2;
    }
    if (GsNat_ResolveServers() == 0) {
        return 3;
    }
    s = GsNat_AddNegotiation();
    if (s == 0) {
        return 1;
    }
    s->gameSocket = gameSocket;
    s->clientIndex = clientIndex;
    s->cookie = cookie;
    /* the two functions and their pointer come in as numbers */
    s->progress = (void (*)(int, void *))progress;
    s->completed = (void (*)(int, int, SocketAddress *, void *))completed;
    s->user = (void *)user;
    s->socket = Gs_OpenSocket(ADDRESS_FAMILY_IPV4, SOCKET_TYPE_DATAGRAM, 0);
    s->retries = 0;
    s->hasPeerPing = 0;
    s->hasAnsweredPing = 0;
    s->peerAddress = 0;
    s->peerPort = 0;
    s->retryLimit = 0;
    if (s->socket == -1) {
        GsNat_RemoveNegotiation(s);
        return 2;
    }
    GsNat_SendInitialPackets(s);
    return 0;
}
