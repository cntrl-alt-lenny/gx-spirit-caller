/* WM_Initialize: sets up the library in the caller's memory (0xf00 bytes, 32-byte aligned) and
 * starts the radio's side of it. */
#include "../game/wireless_library.h"
#include <nitro/wm.h>

int WM_Initialize(void *memory, WmCallback callback, int dma) {
    WmWork *work;
    int result = WM_Init((int)memory, dma);

    if (result != 0) {
        return result;
    }

    WMi_SetCallbackTable(WM_COMMAND_INITIALIZE, (int)callback);
    work = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_COMMAND_INITIALIZE, 3, work->unk000, work->status,
        work->eventBuffer);

    return (result == 0) ? WM_ERRCODE_OPERATING : result;
}
