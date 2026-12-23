/* func_0203315c — linear teardown sequence, null-guarded */

extern void func_02033438(void *p);
extern void func_02033464(void *p);
extern void func_020326d0(void *p);
extern void func_0203276c(void *p);
extern int func_02032e18(void *context, void *p);
extern void func_02032628(int v);
extern void func_020325d0(int v);

void func_0203315c(void *p)
{
    if (p == 0)
        return;
    func_02033438(p);
    func_02033464(p);
    func_020326d0(p);
    func_0203276c(p);
    func_02032e18(p, p);
    func_02032628(0);
    func_020325d0(0);
}
