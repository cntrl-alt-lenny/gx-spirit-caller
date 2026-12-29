#include "../game/wireless_library.h"
#include <nitro/wm.h>

/* Initialise local work before giving the other processor its three buffers. */
int WM_Initialize(void *memory, WmCallback callback, int dma) {
    WmWork *work;
    int result = WM_Init((int)memory, dma);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }

    WMi_SetCallbackTable(WM_COMMAND_INITIALIZE, (int)callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_COMMAND_INITIALIZE, 3, work->sharedWork, work->status,
        work->eventBuffer);

    return (result == WM_ERRCODE_SUCCESS) ? WM_ERRCODE_OPERATING : result;
}
