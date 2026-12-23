#include <nitro/os_sync.h>

extern void SOCLi_FreeCommandPacket(void *b);

int SOCLi_SendCommandPacket(void *a, void *b) {
    int flag;
    int result;
    flag = (b == 0) || ((*(signed char *)((char *)b + 0xd) & 1) != 0);
    result = OS_SendMessage(a, b, flag);
    if (result == 0) {
        SOCLi_FreeCommandPacket(b);
    }
    return (result != 0) ? 0 : -0x2a;
}
