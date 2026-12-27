#include <nitro/os_sync.h>

extern void SOCLi_FreeCommandPacket(void *packet);

int SOCLi_SendCommandPacket(void *pipe, void *packet) {
    int flag;
    int result;

    flag = (packet == 0) || ((*(signed char *)((char *)packet + 0xd) & 1) != 0);
    result = OS_SendMessage(pipe, packet, flag);
    if (result == 0) {
        SOCLi_FreeCommandPacket(packet);
    }
    return (result != 0) ? 0 : -0x2a;
}
