/* func_0200a978 — stack-arg call, guard, then two more calls (clean wrapper). */

extern int  func_02035184(void *a, void *b, int c, int d, int e);
extern void func_0200585c(void *fn);
extern void func_02035198(void);
extern void func_020379a8(int v);
extern int  data_020c3ec0;
extern int  data_02106978;

void func_0200a978(void)
{
    if (func_02035184(&data_020c3ec0, &data_02106978, 0x80000, 0xa, 0x18))
        func_0200585c((void *)func_02035198);
    func_020379a8(1);
}
