/* The address that the text "a.b.c.d" names, or -1. */
#include "../game/datagrams.h"
#include "../game/gs_sockets.h"

int Gs_ParseIpv4Address(char *text) {
    int out;
    if (SOC_InetAtoN(text, &out) == 0) {
        return -1;
    }
    return out;
}
