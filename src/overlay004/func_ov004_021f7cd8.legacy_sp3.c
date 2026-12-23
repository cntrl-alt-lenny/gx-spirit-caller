#include "ov004_setup_networks.h"

extern const u8 data_ov004_0220988c[NETWORK_MAC_LENGTH];    /* all zero */

/* Hands out the networks found so far and returns how many there are. */
int func_ov004_021f7cd8(FoundNetwork **out) {
    int count = 0;
    int i;
    FoundNetwork *network;

    *out = data_ov004_02293c2c->networks;
    network = *out;
    for (i = 0; i < NETWORK_MAX; i++) {
        if (func_020a7440(network->mac, data_ov004_0220988c, NETWORK_MAC_LENGTH) != 0) {
            count++;
        }
        network++;
    }
    return count;
}
