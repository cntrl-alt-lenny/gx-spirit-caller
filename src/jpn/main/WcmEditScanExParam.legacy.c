#include <nitro/wm_state.h>

#include "../game/library_objects.h"

extern WcmWork *gWcmWork;
extern unsigned char gWcmAnyBssid[];
extern unsigned char gWcmAnyNetworkName[];
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern unsigned short WcmGetNextScanChannel(int previous);
extern void func_02094688(void *src, void *dst, int n);

void WcmEditScanExParam(char *bssid, unsigned char *ssid, unsigned int option) {
    unsigned short period;
    const unsigned int scanOptions = WCM_OPTION_SET_UNK100000 | WCM_OPTION_UNK100000;

    WCM_UpdateOption(option);
    gWcmWork->scanParam.scanBuffer = gWcmWork->recvBuffer;
    gWcmWork->scanParam.scanBufferSize = 0x400;
    gWcmWork->scanParam.channelList = (1 << WcmGetNextScanChannel(0)) >> 1;
    period = gWcmWork->scanPeriod;
    if (period == 0) {
        period = WM_GetDispersionScanPeriod();
    }
    gWcmWork->scanParam.maxChannelTime = period;
    gWcmWork->scanParam.scanType = (gWcmWork->option & scanOptions) != scanOptions;
    if (bssid == 0) {
        func_02094688(gWcmAnyBssid, gWcmWork->scanParam.bssid, 6);
    } else {
        func_02094688(bssid, gWcmWork->scanParam.bssid, 6);
    }
    if (ssid == 0 || ssid == gWcmAnyNetworkName) {
        func_02094688(gWcmAnyNetworkName, gWcmWork->scanParam.ssid, 0x20);
        gWcmWork->scanParam.ssidLength = 0;
    } else {
        int i;

        func_02094688(ssid, gWcmWork->scanParam.ssid, 0x20);
        for (i = 0; i < 0x20; i++) {
            if (*ssid == 0) {
                break;
            }
            ssid++;
        }
        gWcmWork->scanParam.ssidLength = i;
    }
    gWcmWork->scanCount = 0;
}
