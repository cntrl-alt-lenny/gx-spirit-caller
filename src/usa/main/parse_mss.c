/* Reads the largest segment size the peer takes from the TCP options; 536 without the option. */
#include "../game/cps.h"

void parse_mss(CpsTcpHeader *packet, CpsSocket *socket) {
    int remaining;
    u8 *option = (u8 *)packet + sizeof(CpsTcpHeader);

    socket->peerMss = 536;
    remaining = (packet->dataOffset & 0xf0) / 4 - (int)sizeof(CpsTcpHeader);
    while (remaining-- != 0) {
        switch (*option++) {
        case 0: return; /* end of the list */
        case 1: break;  /* no operation */
        case 2:         /* maximum segment size */
            socket->peerMss = (option[1] << 8) | option[2];
            option += 3;
            remaining -= 3;
            break;
        default: {
            int size = *option - 1;

            remaining -= size;
            option += size;
            break;
        }
        }
    }
}
