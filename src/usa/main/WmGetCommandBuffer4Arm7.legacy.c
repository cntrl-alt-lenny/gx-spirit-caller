#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

extern char data_021a8c50[];
extern int OS_JamMessage(void *queue, unsigned short *value, int flagarg);

unsigned short *WmGetCommandBuffer4Arm7(void) {
    unsigned short *msg;
    if (OS_ReceiveMessage(data_021a8c50, &msg, 0) == 0) {
        return 0;
    }
    DC_InvalidateRange(msg, 2);
    if (*msg & 0x8000) {
        return msg;
    }
    OS_JamMessage(data_021a8c50, msg, 1);
    return 0;
}
