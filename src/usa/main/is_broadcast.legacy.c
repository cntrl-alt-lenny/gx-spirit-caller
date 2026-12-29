#include "../game/network_packets.h"
#include "../game/cps_addresses.h"

/* A local address is a broadcast address when all its host bits are set. */

int is_broadcast(int address) {
    int r = 0;

    if (ip_islocal(address) != 0) {
        int inv = ~gSubnetMask;

        if ((inv & address) == inv) {
            r = 1;
        }
    }
    return r;
}
