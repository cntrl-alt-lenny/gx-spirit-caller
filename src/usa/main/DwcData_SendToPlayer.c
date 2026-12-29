#include "../game/datagrams.h"

extern struct Gt2Connection *Dwc_FindPlayerConnection(int key);
struct Gt2Connection;

void DwcData_SendToPlayer(int recipientId, void *data, int size, int reliable) {
    Gt2_SendMessage(Dwc_FindPlayerConnection(recipientId), data, size, reliable);
}
