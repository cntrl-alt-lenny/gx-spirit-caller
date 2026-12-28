#include "ov004_wifi.h"

int Ov004_InitializeWh(void) {
    gOv004_WhWork->incomingBytes = 0;
    gOv004_WhWork->outgoingBytes = 0;
    gOv004_WhWork->unk48 = 0;
    gOv004_WhWork->unk50 = 0;
    gOv004_WhWork->onlineMask = 1;
    gOv004_WhWork->lastFailure = 0;
    gOv004_WhWork->host.beaconInfo = 0;
    gOv004_WhWork->host.beaconInfoSize = 0;
    gOv004_WhWork->allowJoin = 0;
    return Ov004_StartWhDriver() != 0;
}
