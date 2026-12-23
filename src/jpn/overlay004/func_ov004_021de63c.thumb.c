#pragma thumb on
#include "ov004_aoss.h"
/* Turns the driver's description of a network into an entry of the list. */
void func_ov004_021de63c(WMBssDesc *desc, AossScanEntry *entry) {
    int i;
    int count;
    int mode;
    entry->length = desc->nameLength;
    MIi_CpuCopy16(desc->name, entry->name, sizeof(entry->name));
    entry->channel = desc->channel;
    MIi_CpuCopy16(desc->bssid, entry->bssid, sizeof(entry->bssid));
    count = 0;
    for (i = 0; i < 12; i++) {
        if (desc->supportedRates & data_ov004_0220a0ac[i].mask) {
            entry->rates[count] = data_ov004_0220a0ac[i].rate;
            if (desc->basicRates & data_ov004_0220a0ac[i].mask) entry->rates[count] |= 0x80;
            count++;
        }
    }
    entry->rateCount = count;
    entry->beaconPeriod = desc->beaconPeriod;
    mode = desc->capabilities & 3;
    if (mode == 1) {
        entry->flags = 1;
    } else if (mode == 2) {
        entry->flags = 2;
    } else {
        entry->flags = 0;
    }
}
