/* WM_MeasureChannel: asks how busy a radio channel is. */
#include "../game/wireless_library.h"
#include <nitro/wm.h>

/* `how` and `threshold` are guesses: every caller gives 3 and 17. */
int WM_MeasureChannel(WmCallback callback, int how, int threshold, int channel,
    unsigned short time) {
    int result;
    unsigned short command[5];

    WMi_GetSystemWork();
    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(WM_COMMAND_MEASURE_CHANNEL, (int)callback);
    command[0] = WM_COMMAND_MEASURE_CHANNEL;
    command[1] = (unsigned short)how;
    command[2] = (unsigned short)threshold;
    command[3] = (unsigned short)channel;
    command[4] = time;
    result = WMi_SendCommandDirect(command, sizeof(command));
    if (result == 0) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
