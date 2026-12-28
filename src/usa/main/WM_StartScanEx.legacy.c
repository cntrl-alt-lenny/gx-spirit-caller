#include <nitro/wm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

/* The command as it is sent. */
typedef struct {
    unsigned short command, channelList;
    void *scanBuffer;
    unsigned short scanBufferSize, maxChannelTime;
    unsigned char bssid[6];
    unsigned short scanType, ssidLength;
    unsigned char ssid[32];
    unsigned short unk34;
} Packet;

extern void func_02094688(const void *src, void *dst, unsigned int size);

int WM_StartScanEx(WmCallback callback, WcmScanParam *param) {
    Packet pkt;
    int rc = WMi_CheckStateEx(3, WM_STATE_IDLE, 3, 5);

    if (rc != 0) {
        return rc;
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
    if (param->ssidLength > 0x20) {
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
    pkt.command = WM_COMMAND_START_SCAN_EX;
    pkt.channelList = param->channelList;
    pkt.scanBuffer = param->scanBuffer;
    pkt.scanBufferSize = param->scanBufferSize;
    pkt.maxChannelTime = param->maxChannelTime;
    func_02094688(param->bssid, pkt.bssid, 6);
    pkt.scanType = param->scanType;
    pkt.unk34 = param->unk34;
    pkt.ssidLength = param->ssidLength;
    func_02094688(param->ssid, pkt.ssid, 0x20);
    rc = WMi_SendCommandDirect(&pkt, 0x3c);
    if (rc == 0) {
        rc = WM_ERRCODE_OPERATING;
    }
    return rc;
}
