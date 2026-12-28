struct LinkTask;
extern struct LinkTask *gWifiLinkTask;

void Wifi_SetLinkTask(struct LinkTask *task) {
    gWifiLinkTask = task;
}
