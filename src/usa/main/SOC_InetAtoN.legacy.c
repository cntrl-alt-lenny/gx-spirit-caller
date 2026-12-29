/* SOC_InetAtoN: on a non-zero SOCL_InetAtoH(p) result, byte-swap it into
 * *out and report success. */

#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

int SOC_InetAtoN(void *p, int *out) {
    unsigned int v = SOCL_InetAtoH(p);
    if (v == 0) {
        return 0;
    }
    *out = ((v >> 24) & 0x000000FF) | ((v >> 8) & 0x0000FF00) |
           ((v << 8) & 0x00FF0000) | ((v << 24) & 0xFF000000);
    return 1;
}
