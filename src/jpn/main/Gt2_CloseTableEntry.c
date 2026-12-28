#include "../game/datagrams.h"

extern void Gt2_CloseConnectionNow(Gt2Connection *connection);

void Gt2_CloseTableEntry(void *entry, void *arg) {
    Gt2Connection **slot = entry;

    Gt2_CloseConnectionNow(*slot);
}
