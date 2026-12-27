/* func_02034238 — guarded calls then clear a global */

extern void *Wifi_GetLinkTask(void);
extern int  func_02046ae0(void);
extern void *func_0203268c(void);
extern int Wifi_EndMatch(void *);
extern int  data_0219b2dc;

void func_02034238(void)
{
    if (!Wifi_GetLinkTask())
        return;
    if (func_02046ae0() > 1) {
        Wifi_EndMatch(func_0203268c());
    }
    data_0219b2dc = 0;
}
