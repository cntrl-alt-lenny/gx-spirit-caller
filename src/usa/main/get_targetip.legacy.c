#include "../game/network_packets.h"
#include "../game/cps_addresses.h"

int get_targetip(int address) {
    if (ip_islocal(address)) {
        return address;
    }
    return gGatewayIpAddress;
}
