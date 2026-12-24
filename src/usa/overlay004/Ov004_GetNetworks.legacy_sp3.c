#include "ov004_wifi.h"

extern const u8 gOv004_NoNetworkMac[NETWORK_MAC_LENGTH];    /* all zero */

/* Hands out the networks found so far and returns how many there are. */
int Ov004_GetNetworks(Network **out) {
    int count = 0;
    int i;
    Network *network;

    *out = gOv004_NetworkSearch->found;
    network = *out;
    for (i = 0; i < NETWORK_MAX; i++) {
        if (memcmp(network->bssid, gOv004_NoNetworkMac, NETWORK_MAC_LENGTH) != 0) {
            count++;
        }
        network++;
    }
    return count;
}
