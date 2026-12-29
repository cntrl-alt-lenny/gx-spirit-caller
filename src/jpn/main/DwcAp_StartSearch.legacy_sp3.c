#include "../game/dwc_service_data.h"
#include "../game/dwc_ap_scan.h"
#include "../game/wireless_scan.h"

/* Starts a search of the wireless manager on a channel, numbered from 0 (above 12 counts as
 * 12). */
void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options) {
    if (channel > 12) {
        channel = 12;
    }
    WCM_SearchAsync(bssid, ssid, options | gDwcApSearchChannelMasks[channel]);
}
