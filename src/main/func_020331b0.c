/* func_020331b0 — linear teardown sequence, null-guarded */

extern int Wifi_LogOut(void *p);
extern void func_020334b4(void *p);
extern void func_02032724(void *ctx);
extern void func_020327c0(void *context);
extern int func_02032e6c(void *context, void *p);
extern void func_0203267c(void *v);
extern void Link_SetKind(int v);

void func_020331b0(void *p)
{
    if (p == 0)
        return;
    Wifi_LogOut(p);
    func_020334b4(p);
    func_02032724(p);
    func_020327c0(p);
    func_02032e6c(p, p);
    func_0203267c(0);
    Link_SetKind(0);
}
