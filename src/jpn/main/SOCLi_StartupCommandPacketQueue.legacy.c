#include "../game/socket_service.h"
#include "../game/socket_config.h"
#include "../game/message_queues.h"

#include <nitro/os_sync.h>

struct CommandPacket;

int SOCLi_StartupCommandPacketQueue(int n) {
    int body = (n * 0x2c + 3) & ~3;
    int hdr = (n * 4 + 3) & ~3;
    char *mem;
    char *p;

    mem = gSoclConfig->alloc(body + hdr);
    if (mem == 0) {
        return -1;
    }
    OS_InitMessageQueue(&gSoclCommandPacketQueue, mem, n);
    for (p = mem + hdr; n > 0; n--, p += 0x2c) {
        SOCLi_FreeCommandPacket((struct CommandPacket *)p);
    }
    gSoclCommandPacketBuffer = mem;
    return 0;
}
