#include "../game/ipv4.h"
extern char gSocInetNtoaBuffer[];

extern char *SOC_InetNtoP(int family, const void *src, char *buf, unsigned int len);

char *SOC_InetNtoA(InAddr address) {
    SOC_InetNtoP(2, &address, gSocInetNtoaBuffer, 0x10);
    return gSocInetNtoaBuffer;
}
