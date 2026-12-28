#include <nitro/mi.h>
#include "../game/wifi_session.h"

void *Wifi_AllocateClearedBlock(WifiSession *session, int size, int align) {
    void *block = session->alloc(size, align);

    if (block != 0) {
        MI_CpuFill8(block, 0, size);
    }
    return block;
}
