extern const int gDwcApSearchChannelMasks[13]; /* one option word per channel number */
extern int WCM_SearchAsync(const unsigned char *bssid, const unsigned char *ssid, unsigned int options);

/* Starts a search of the wireless manager on a channel, numbered from 0 (above 12 counts as
 * 12). */
void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options) {
    if (channel > 12) {
        channel = 12;
    }
    WCM_SearchAsync(bssid, ssid, options | gDwcApSearchChannelMasks[channel]);
}
