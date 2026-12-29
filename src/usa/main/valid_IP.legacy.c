#include "../game/network_packets.h"

int valid_IP(int source, int destination) {
    if (source != 0 && source != -1 && destination != 0 && destination != -1) {
        return 1;
    }
    return 0;
}
