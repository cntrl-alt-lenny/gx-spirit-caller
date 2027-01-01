#include "game/wireless_library.h"

#include <nitro/wm.h>

typedef struct {
    unsigned short command;
    unsigned short channel;
    void *foundParent;
    unsigned short time;
    unsigned char mac[6];
} StartScanCommand;

/* Looks on one channel (1 to 14) for a parent; what it finds goes to parameter->foundParent. */
int WM_StartScan(WmCallback callback, WmScanParameter *parameter) {
    StartScanCommand packet;
    int result;

    result = WMi_CheckStateEx(3, WM_STATE_IDLE, WM_STATE_3, WM_STATE_SCAN);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (parameter == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (parameter->foundParent == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (parameter->channel < 1 || parameter->channel > 14) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_COMMAND_START_SCAN, (int)callback);
    packet.command = WM_COMMAND_START_SCAN;
    packet.channel = parameter->channel;
    packet.foundParent = parameter->foundParent;
    packet.time = parameter->time;
    packet.mac[0] = parameter->mac[0];
    packet.mac[1] = parameter->mac[1];
    packet.mac[2] = parameter->mac[2];
    packet.mac[3] = parameter->mac[3];
    packet.mac[4] = parameter->mac[4];
    packet.mac[5] = parameter->mac[5];
    result = WMi_SendCommandDirect(&packet, sizeof(packet));
    if (result == WM_ERRCODE_SUCCESS) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
