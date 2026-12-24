#include "ov004_wifi.h"

extern int WM_GetSharedDataAddress(RoundQueue *info, PacketRound *set, int aid);

void *Ov004_GetWhSharedData(int aid) {
    return (void *)WM_GetSharedDataAddress(&gOv004_WhWork->packets, &gOv004_WhWork->latest,
                                           aid);
}
