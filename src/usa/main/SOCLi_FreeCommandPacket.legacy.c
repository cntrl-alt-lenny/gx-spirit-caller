/* SOCLi_FreeCommandPacket: if a0, OS_SendMessage(&tbl, a0, 0). Legacy 1.2/sp2p3. */
#include <nitro/os_sync.h>

extern char data_0219ec40[];

void SOCLi_FreeCommandPacket(void *packet) {
    if (packet == 0) {
        return;
    }
    OS_SendMessage(data_0219ec40, packet, 0);
}
