#include "../game/datagrams.h"

/* Compares the connections that two table items point to: by address, then by port. */
int Gt2_CompareEndpoints(void *a, void *b) {
    Gt2Connection *first = *(Gt2Connection **)a;
    Gt2Connection *second = *(Gt2Connection **)b;

    if (first->address != second->address) {
        return first->address - second->address;
    }
    return (short)(first->port - second->port);
}
