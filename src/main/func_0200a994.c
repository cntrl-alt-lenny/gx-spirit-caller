/* func_0200a994 — stack-arg call, guard, then two more calls (clean wrapper). */

extern int  func_020351d4(void *a, void *b, int c, int d, int e);
extern void func_02005878(void *fn);
extern void func_020351e8(void);
extern void func_020379f8(int v);
extern int  data_020c3fa0;
extern int  data_02106a58;

void func_0200a994(void)
{
    if (func_020351d4(&data_020c3fa0, &data_02106a58, 0x80000, 0xa, 0x18))
        func_02005878((void *)func_020351e8);
    func_020379f8(1);
}
