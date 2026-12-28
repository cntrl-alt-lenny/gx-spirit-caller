#include <nitro/os_sync.h>

typedef struct {
    char _0[0x18];
    void *(*alloc)(int size);
} vt_0206c074_t;

extern vt_0206c074_t *gSoclConfig;
extern char gSoclCommandPacketQueue[];
extern void *gSoclCommandPacketBuffer;
extern void SOCLi_FreeCommandPacket(void *packet);

int SOCLi_StartupCommandPacketQueue(int n) {
    int body = (n * 0x2c + 3) & ~3;
    int hdr = (n * 4 + 3) & ~3;
    char *mem;
    char *p;

    mem = gSoclConfig->alloc(body + hdr);
    if (mem == 0) {
        return -1;
    }
    OS_InitMessageQueue(gSoclCommandPacketQueue, mem, n);
    for (p = mem + hdr; n > 0; n--, p += 0x2c) {
        SOCLi_FreeCommandPacket(p);
    }
    gSoclCommandPacketBuffer = mem;
    return 0;
}
