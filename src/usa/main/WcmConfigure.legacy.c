#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/mi.h>
#include "../game/library_objects.h"

/* The bytes from an address to the next multiple of four. */
#define BYTES_TO_ALIGN(address) ((4 - ((address) & 3)) & 3)

/* Keeps the callback and the settings, and clears the buffer for the access point list. A buffer
 * too small for the list's head is not used. */
void WcmConfigure(const WcmConfig *config, void (*notify)(void *event)) {
    if (config == 0) {
        gWcmWork->dmaNo = 3;
        gWcmWork->apList = 0;
        gWcmWork->apListSize = 0;
        gWcmWork->apListMode = 0;
    } else {
        gWcmWork->dmaNo = config->dmaNo & 3;
        if (BYTES_TO_ALIGN((unsigned int)config->apListBuffer) + sizeof(WcmApList) > config->apListSize) {
            gWcmWork->apList = 0;
            gWcmWork->apListSize = 0;
        } else {
            gWcmWork->apList = (WcmApList *)(((unsigned int)config->apListBuffer + 3) & ~3);
            gWcmWork->apListSize = config->apListSize - BYTES_TO_ALIGN((unsigned int)config->apListBuffer);
            MI_CpuFill8(gWcmWork->apList, 0, gWcmWork->apListSize);
        }
        gWcmWork->apListMode = config->apListMode;
    }
    gWcmWork->notify = notify;
}
