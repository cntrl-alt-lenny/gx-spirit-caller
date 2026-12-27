/* func_0203315c — linear teardown sequence, null-guarded */

extern int Wifi_LogOut(void *p);
extern void func_02033464(void *p);
extern void func_020326d0(void *ctx);
extern void func_0203276c(void *context);
extern int func_02032e18(void *context, void *p);
extern void func_02032628(void *v);
extern void Link_SetKind(int v);

void func_0203315c(void *p)
{
    if (p == 0)
        return;
    Wifi_LogOut(p);
    func_02033464(p);
    func_020326d0(p);
    func_0203276c(p);
    func_02032e18(p, p);
    func_02032628(0);
    Link_SetKind(0);
}
