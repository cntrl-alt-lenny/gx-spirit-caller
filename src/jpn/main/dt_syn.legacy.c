/* Takes a SYN segment: for a socket that has this peer already, else for a listening one, which it
 * looks for a second time after other threads have run. `size` is the length of the data. */
#include <nitro/os_sync.h>

#include "../game/cps.h"

extern int find_specific_socket(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_syn_LISTEN(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket);
extern CpsSocket *check_listener(CpsIpHeader *header, CpsTcpHeader *packet);
extern int valid_IP(int source, int destination);

void dt_syn(CpsIpHeader *header, CpsTcpHeader *packet, int size) {
    CpsSocket *socket;

    if (!valid_IP(Net_Read32(header->source), Net_Read32(header->destination))) {
        return;
    }
    if (find_specific_socket(header, packet, size)) {
        return;
    }
    socket = check_listener(header, packet);
    if (socket != NULL) {
        dt_syn_LISTEN(header, packet, socket);
        return;
    }
    OS_YieldThread();
    socket = check_listener(header, packet);
    if (socket != NULL) {
        dt_syn_LISTEN(header, packet, socket);
    }
}
