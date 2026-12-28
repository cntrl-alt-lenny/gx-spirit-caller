#include "../game/datagrams.h"

extern int gGsServiceStatus;
extern GsNatNegotiation *GsNat_AddNegotiation(void);
extern int Gs_OpenSocket(int family, int type, int protocol);
extern void GsNat_RemoveNegotiation(void *key);
extern void GsNat_SendInitialPackets(GsNatNegotiation *negotiation);

int GsNat_StartNegotiation(int a, int b, int c, int d, int e, int f) {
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
    s->gameSocket = a;
    s->clientIndex = c;
    s->cookie = b;
    /* the two functions and their pointer come in as numbers */
    s->progress = (void (*)(int, void *))d;
    s->completed = (void (*)(int, int, SocketAddress *, void *))e;
    s->user = (void *)f;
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
