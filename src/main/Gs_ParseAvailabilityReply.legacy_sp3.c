#include <runtime/string.h>

typedef struct {
    char _pad0[0x6];
    unsigned short x6;
} Hdr;

extern Hdr gGsAvailabilityCheck;
extern unsigned char gGsAvailabilityAddress_Ip[];
extern unsigned char gGsAvailabilityReplyHeader[];

int Gs_ParseAvailabilityReply(signed char *name, int len, unsigned char *hdr, int *out) {
    int v;

    if (len < 7) {
        return 1;
    }
    if (memcmp(hdr + 4, gGsAvailabilityAddress_Ip, 4) != 0) {
        return 1;
    }
    if (*(unsigned short *)(hdr + 2) != gGsAvailabilityCheck.x6) {
        return 1;
    }
    if (memcmp((unsigned char *)name, gGsAvailabilityReplyHeader, 3) != 0) {
        return 1;
    }
    v = (name[3] << 24) & 0xff000000;
    v |= (name[4] << 16) & 0xff0000;
    v |= (name[5] << 8) & 0xff00;
    v |= name[6] & 0xff;
    *out = v;
    return 0;
}
