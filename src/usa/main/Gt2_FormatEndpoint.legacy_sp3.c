#include "../game/peer_socket.h"
#include "../game/ipv4.h"
#include "../game/network_text.h"

#include <runtime/stdio.h>

extern char gGt2EndpointFormat[];
extern char gGt2AddressOnlyFormat[];
extern int gGt2EndpointBufferIndex;
extern char gGt2EndpointTextBuffers[2][0x16];

char *Gt2_FormatEndpoint(unsigned int addr, int port, char *buf) {
    InAddr in;
    int idx;

    if (buf == 0) {
        idx = gGt2EndpointBufferIndex ^ 1;
        buf = gGt2EndpointTextBuffers[idx];
        gGt2EndpointBufferIndex = idx;
    }
    if (addr != 0) {
        in.addr = addr;
        if (port != 0) {
            sprintf(buf, gGt2EndpointFormat, SOC_InetNtoA(in), port);
        } else {
            sprintf(buf, gGt2AddressOnlyFormat, SOC_InetNtoA(in));
        }
    } else if (port == 0) {
        buf[0] = 0;
    } else {
        sprintf(buf, gGt2PortOnlyFormat, port);
    }
    return buf;
}
