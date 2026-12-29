#include "../game/gs_sockets.h"
#include "../game/ipv4.h"
extern char gSocInetNtoaBuffer[];

char *SOC_InetNtoA(InAddr address) {
    SOC_InetNtoP(2, &address, gSocInetNtoaBuffer, 0x10);
    return gSocInetNtoaBuffer;
}
