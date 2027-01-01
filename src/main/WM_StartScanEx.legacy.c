#include <nitro/wm.h>
#include "game/library_objects.h"
#include "game/wireless_library.h"

/* WMi_SendCommandDirect copies all 60 bytes. The last field written ends at byte 55. */
typedef struct {
    unsigned short command, channelList;
    void *scanBuffer;
    unsigned short scanBufferSize, maxChannelTime;
    unsigned char bssid[6];
    unsigned short scanType, ssidLength;
    unsigned char ssid[32];
    unsigned short unk34;
    unsigned char unk38[4];
} ScanCommand;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int WM_StartScanEx(WmCallback callback, WcmScanParam *param) {
    ScanCommand command;
    int result = WMi_CheckStateEx(3, WM_STATE_IDLE, WM_STATE_3, WM_STATE_SCAN);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (param == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (param->scanBuffer == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (param->scanBufferSize > 0x400) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (param->ssidLength > (int)sizeof(param->ssid)) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (param->scanType != 0 && param->scanType != 1 && param->scanType != 2 &&
        param->scanType != 3) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((unsigned short)(param->scanType + 0xfffe) <= 1) {
        if (param->unk34 > 0x20) {
            return WM_ERRCODE_INVALID_PARAM;
        }
    }
    WMi_SetCallbackTable(WM_COMMAND_START_SCAN_EX, (int)callback);
    command.command = WM_COMMAND_START_SCAN_EX;
    command.channelList = param->channelList;
    command.scanBuffer = param->scanBuffer;
    command.scanBufferSize = param->scanBufferSize;
    command.maxChannelTime = param->maxChannelTime;
    MI_CpuCopyBytes(param->bssid, command.bssid, sizeof(command.bssid));
    command.scanType = param->scanType;
    command.unk34 = param->unk34;
    command.ssidLength = param->ssidLength;
    MI_CpuCopyBytes(param->ssid, command.ssid, sizeof(command.ssid));
    result = WMi_SendCommandDirect(&command, sizeof(command));
    if (result == WM_ERRCODE_SUCCESS) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
