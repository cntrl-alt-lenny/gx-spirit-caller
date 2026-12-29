#include <nitro/os_format.h>

extern char gSocIpAddressFormat[];
extern void MI_CpuCopyBytes(const void *src, void *dst, int n);
extern void SOC_U32to4U8(unsigned int v, unsigned char *dst);

char *SOC_InetNtoP(int family, const void *src, char *buf, unsigned int len) {
    unsigned int addr;
    unsigned char b[4];

    if (family != 2) {
        return 0;
    }
    if (len < 0x10) {
        return 0;
    }
    MI_CpuCopyBytes(src, &addr, 4);
    SOC_U32to4U8(addr, b);
    OS_SNPrintf(buf, 0x10, gSocIpAddressFormat, b[3], b[2], b[1], b[0]);
    return buf;
}
