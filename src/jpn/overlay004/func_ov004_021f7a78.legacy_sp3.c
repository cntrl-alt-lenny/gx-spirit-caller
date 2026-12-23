#include "ov004_wifi.h"

extern const u8 data_ov004_0220962c[NETWORK_MAC_LENGTH];    /* all zero */

/* Hands out the networks found so far and returns how many there are. */
int func_ov004_021f7a78(Network **out) {
    int count = 0;
    int i;
    Network *network;

    *out = data_ov004_022939cc->found;
    network = *out;
    for (i = 0; i < NETWORK_MAX; i++) {
        if (func_020a734c(network->bssid, data_ov004_0220962c, NETWORK_MAC_LENGTH) != 0) {
            count++;
        }
        network++;
    }
    return count;
}
