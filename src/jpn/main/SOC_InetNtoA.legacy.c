#include "../game/socket_data.h"
#include "../game/gs_sockets.h"
#include "../game/ipv4.h"

char *SOC_InetNtoA(InAddr address) {
    SOC_InetNtoP(2, &address, gSocInetNtoaBuffer, 0x10);
    return gSocInetNtoaBuffer;
}
