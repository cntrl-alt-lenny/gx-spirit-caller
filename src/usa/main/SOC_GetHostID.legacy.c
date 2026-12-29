#include "../game/gs_sockets.h"
#include "../game/sockets.h"

unsigned int SOC_GetHostID(void) {
    unsigned int v = SOCL_GetHostID();

    return ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) &
        0xff000000);
}
