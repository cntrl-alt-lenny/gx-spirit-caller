#include "../game/wireless_library.h"

#include <nitro/wm.h>

typedef struct {
    unsigned short type;
    unsigned short f2;
    void *f4;
    unsigned short f8;
    unsigned char b[6];
} Packet;

extern void WMi_SetCallbackTable(int index, int callback);

int WM_StartScan(WmCallback callback, WmScanParameter *msg) {
    Packet pkt;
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
    pkt.type = 10;
    pkt.f2 = msg->channel;
    pkt.f4 = msg->foundParent;
    pkt.f8 = msg->time;
    pkt.b[0] = msg->mac[0];
    pkt.b[1] = msg->mac[1];
    pkt.b[2] = msg->mac[2];
    pkt.b[3] = msg->mac[3];
    pkt.b[4] = msg->mac[4];
    pkt.b[5] = msg->mac[5];
    rc = WMi_SendCommandDirect(&pkt, 16);
    if (rc == 0) {
        rc = 2;
    }
    return rc;
}
