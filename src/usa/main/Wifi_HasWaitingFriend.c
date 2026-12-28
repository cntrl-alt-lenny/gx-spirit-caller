/* Wifi_HasWaitingFriend: p = Wifi_GetLinkTask(); return p && (p->f440 || p->f444). */
extern int *Wifi_GetLinkTask(void);
int Wifi_HasWaitingFriend(void){
    int *p = Wifi_GetLinkTask();
    if (!p) return 0;
    return (p[0x110] != 0 || p[0x111] != 0) ? 1 : 0;
}
