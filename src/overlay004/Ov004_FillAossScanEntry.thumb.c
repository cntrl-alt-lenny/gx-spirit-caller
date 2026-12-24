#pragma thumb on
#include "ov004_aoss.h"

/* Turns the driver's description of a network into an entry of the list. */
void Ov004_FillAossScanEntry(ClientNetwork *desc, AossScanEntry *entry) {
    int i;
    int count;
    int mode;

    entry->length = desc->nameBytes;
    MIi_CpuCopy16(desc->name, entry->name, sizeof(entry->name));
    entry->channel = desc->channel;
    MIi_CpuCopy16(desc->address, entry->bssid, sizeof(entry->bssid));
    count = 0;
    for (i = 0; i < 12; i++) {
        if (desc->rateMask & gOv004_AossRates[i].mask) {
            entry->rates[count] = gOv004_AossRates[i].rate;
            if (desc->markedRates & gOv004_AossRates[i].mask) {
                entry->rates[count] |= 0x80;
            }
            count++;
        }
    }
    entry->rateCount = count;
    entry->beaconPeriod = desc->beaconInterval;
    mode = desc->flags & 3;
    if (mode == 1) {
        entry->flags = 1;
    } else if (mode == 2) {
        entry->flags = 2;
    } else {
        entry->flags = 0;
    }
}
