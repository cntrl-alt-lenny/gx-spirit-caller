/* func_020341e8 — guarded calls then clear a global */

extern void *Wifi_GetLinkTask(void);
extern int  func_02046a74(void);
extern void *func_02032638(void);
extern int Wifi_EndMatch(void *);
extern int  data_0219b1fc;

void func_020341e8(void)
{
    if (!Wifi_GetLinkTask())
        return;
    if (func_02046a74() > 1) {
        Wifi_EndMatch(func_02032638());
    }
    data_0219b1fc = 0;
}
