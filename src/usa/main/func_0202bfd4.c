/* func_0202bfd4: p = func_02006bf0(data_020c6a00, 4, 0);
 * idx = func_0202b060(a0); r = p[idx] (u16, loaded before the guard);
 * if (p) Task_InvokeLocked(p); return r. */

extern unsigned short *func_02006bf0(void *p, int n, int m);
extern unsigned short  func_0202b060(int id);
extern void            Task_InvokeLocked(void *p);
extern char            data_020c6a00[];

int func_0202bfd4(int a0) {
    unsigned short *p = func_02006bf0(data_020c6a00, 4, 0);
    int idx = func_0202b060(a0);
    unsigned short r = p[idx];
    if (p != 0)
        Task_InvokeLocked(p);
    return r;
}
