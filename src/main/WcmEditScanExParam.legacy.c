#include <nitro/wm_state.h>

typedef struct {
    unsigned char pad0[0x1500];
    unsigned char pad1500[0x764];
    int f2264;
    unsigned char pad2268[0x1c];
} Pre;

typedef struct {
    unsigned char pad[0x2264];
    int f2264;
    unsigned short f2268;
    unsigned char pad226a[0x1a];
    int f2284;
    void *f2288;                /* WcmScanParam.scanBuffer */
    unsigned short f228c;
    unsigned short f228e;
    unsigned short f2290;
    char mac[6];
    unsigned short f2298;
    unsigned short f229a;
    char name[0x20];
} GxState;

extern GxState *gWcmWork;
extern unsigned char data_020bee6c[];
extern unsigned char gWcmAnyBssid[];
extern unsigned char gWcmAnyNetworkName[];
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern unsigned short WcmGetNextScanChannel(int x);
extern void func_02094688(void *src, void *dst, int n);

void WcmEditScanExParam(char *bssid, unsigned char *ssid, unsigned int option) {
    unsigned short v;

    WCM_UpdateOption(option);
    gWcmWork->f2288 = (char *)gWcmWork + 0x1500;
    gWcmWork->f228c = 0x400;
    gWcmWork->f228e = (1 << WcmGetNextScanChannel(0)) >> 1;
    v = gWcmWork->f2268;
    if (v == 0) {
        v = WM_GetDispersionScanPeriod();
    }
    gWcmWork->f2290 = v;
    gWcmWork->f2298 = (gWcmWork->f2264 & 0x300000) != 0x300000;
    if (bssid == 0) {
        func_02094688(gWcmAnyBssid, gWcmWork->mac, 6);
    } else {
        func_02094688(bssid, gWcmWork->mac, 6);
    }
    if (ssid == 0 || ssid == gWcmAnyNetworkName) {
        func_02094688(gWcmAnyNetworkName, gWcmWork->name, 0x20);
        gWcmWork->f229a = 0;
    } else {
        int i;

        func_02094688(ssid, gWcmWork->name, 0x20);
        for (i = 0; i < 0x20; i++) {
            if (*ssid == 0) {
                break;
            }
            ssid++;
        }
        gWcmWork->f229a = i;
    }
    gWcmWork->f2284 = 0;
}
