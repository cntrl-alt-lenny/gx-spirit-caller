#include <runtime/stdio.h>

typedef struct {
    unsigned int s_addr;
} inaddr_02064f84_t;

extern char gGt2EndpointFormat[];
extern char gGt2AddressOnlyFormat[];
extern char gGt2PortOnlyFormat[];
extern int gGt2EndpointBufferIndex;
extern char gGt2EndpointTextBuffers[2][0x16];
extern char *SOC_InetNtoA(inaddr_02064f84_t address);

char *Gt2_FormatEndpoint(unsigned int addr, int port, char *buf) {
    inaddr_02064f84_t in;
    int idx;

    if (buf == 0) {
        idx = gGt2EndpointBufferIndex ^ 1;
        buf = gGt2EndpointTextBuffers[idx];
        gGt2EndpointBufferIndex = idx;
    }
    if (addr != 0) {
        in.s_addr = addr;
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
