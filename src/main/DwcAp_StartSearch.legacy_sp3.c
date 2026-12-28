extern const int gDwcApSearchChannelMasks[13]; /* one option word per channel number */
extern int WCM_SearchAsync(int a, int b, unsigned int options);     /* a, b: the two addresses */

/* Starts a search of the wireless manager on a channel, numbered from 0 (above 12 counts as
 * 12). */
void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options) {
    if (channel > 12) {
        channel = 12;
    }
    WCM_SearchAsync((int)bssid, (int)ssid, options | gDwcApSearchChannelMasks[channel]);
}
