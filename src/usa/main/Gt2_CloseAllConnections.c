/* Closes every connection of the socket at once. */
#include "../game/datagrams.h"

extern void Gt2_CloseTableEntry(int *p);
extern void GsHash_VisitItems(HashTable *table, void (*fn)(int *p), void *c);

void Gt2_CloseAllConnections(Gt2Socket *socket) {
    GsHash_VisitItems(socket->connections, Gt2_CloseTableEntry, 0);
}
