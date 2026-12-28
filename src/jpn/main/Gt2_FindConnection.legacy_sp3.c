#include "../game/datagrams.h"

/* The connection to this address and port, or null. */
Gt2Connection *Gt2_FindConnection(Gt2Socket *socket, int address, unsigned short port) {
    Gt2Connection key;                  /* only what the table compares is filled in */
    Gt2Connection *keyPointer;
    Gt2Connection **item;

    key.address = address;
    key.port = port;
    keyPointer = &key;
    item = GsHash_FindItem(socket->connections, &keyPointer);
    return item ? *item : 0;
}
