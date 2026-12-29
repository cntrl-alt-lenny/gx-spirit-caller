#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    unsigned short command;
    unsigned short pad02;
    void *receiveBuffer;        /* 0x04 */
    int receiveSize;            /* 0x08: of half the buffer */
    void *sendBuffer;           /* 0x0c */
    int sendSize;               /* 0x10 */
    WmMpOptions options;        /* 0x14 */
} StartMpCommand;               /* 0x30 bytes */

/* Each receive half and the send buffer must have a size divisible by 32. */
int WMi_StartMP(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, const WmMpOptions *options) {
    WmStatus *status;
    int result;

    status = ((WmWork *)WMi_GetSystemWork())->status;

    result = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }

    DC_InvalidateRange(&status->isChild, sizeof(status->isChild));
    DC_InvalidateRange(&status->childMpReady, sizeof(status->childMpReady));
    if (status->isChild != 0) {
        if (status->childMpReady != 1) {
            return WM_ERRCODE_ILLEGAL_STATE;
        }
    }

    DC_InvalidateRange(&status->mpStarted, sizeof(status->mpStarted));
    if (status->mpStarted == 1) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }

    if ((receiveSize & 0x3f) != 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((sendSize & 0x1f) != 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }

    DC_InvalidateRange(&status->skipMpSizeCheck, sizeof(status->skipMpSizeCheck));
    if (status->skipMpSizeCheck == 0) {
        if (receiveSize < WM_GetMPReceiveBufferSize()) {
            return WM_ERRCODE_INVALID_PARAM;
        }
        if (sendSize < WM_GetMPSendBufferSize()) {
            return WM_ERRCODE_INVALID_PARAM;
        }
    }

    WMi_SetCallbackTable(WM_COMMAND_START_MP, (int)callback);

    {
        StartMpCommand command;

        Fill32(0, &command, sizeof(command));
        command.command = WM_COMMAND_START_MP;
        command.receiveBuffer = receiveBuffer;
        command.receiveSize = (unsigned int)receiveSize >> 1;
        command.sendBuffer = sendBuffer;
        command.sendSize = sendSize;
        Copy32(options, &command.options, sizeof(command.options));

        result = WMi_SendCommandDirect(&command, sizeof(command));
    }

    return (result == WM_ERRCODE_SUCCESS) ? WM_ERRCODE_OPERATING : result;
}
