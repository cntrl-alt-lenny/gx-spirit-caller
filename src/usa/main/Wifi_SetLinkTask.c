/* Wifi_SetLinkTask: write u32 at gWifiLinkTask+0x0. */

extern char gWifiLinkTask[];

void Wifi_SetLinkTask(void *p) {
    *(void **)gWifiLinkTask = p;
}
