#include "../game/wireless_library.h"

#include <nitro/wm.h>

typedef struct {
    unsigned short command;
    unsigned short channel;
    void *foundParent;
    unsigned short time;
    unsigned char mac[6];
} StartScanCommand;

int WM_StartScan(WmCallback callback, WmScanParameter *msg) {
    StartScanCommand pkt;
    int rc;

    rc = WMi_CheckStateEx(3, 2, 3, 5);
    if (rc != 0) {
        return rc;
    }
    if (msg == 0) {
        return 6;
    }
    if (msg->foundParent == 0) {
        return 6;
    }
    if (msg->channel < 1 || msg->channel > 14) {
        return 6;
    }
    WMi_SetCallbackTable(10, (int)callback);
    pkt.command = 10;
    pkt.channel = msg->channel;
    pkt.foundParent = msg->foundParent;
    pkt.time = msg->time;
    pkt.mac[0] = msg->mac[0];
    pkt.mac[1] = msg->mac[1];
    pkt.mac[2] = msg->mac[2];
    pkt.mac[3] = msg->mac[3];
    pkt.mac[4] = msg->mac[4];
    pkt.mac[5] = msg->mac[5];
    rc = WMi_SendCommandDirect(&pkt, 16);
    if (rc == 0) {
        rc = 2;
    }
    return rc;
}
