#include "../game/datagrams.h"

extern struct Gt2Connection *Dwc_FindPlayerConnection(int key);
struct Gt2Connection;

void DwcData_SendToPlayer(int self, void *a, int b, int c) {
    Gt2_SendMessage(Dwc_FindPlayerConnection(self), a, b, c);
}
