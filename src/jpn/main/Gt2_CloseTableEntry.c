#include "../game/peer_socket.h"
#include "../game/datagrams.h"

void Gt2_CloseTableEntry(void *entry, void *arg) {
    Gt2Connection **slot = entry;

    Gt2_CloseConnectionNow(*slot);
}
