extern void func_020060f4(int *out_a, int *out_b);
extern void func_02006110(int *out_a, int *out_b);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern void *func_02006bf0(void *ptr, int a, int b);
extern void Task_Invoke(void *p);
extern void *func_0201d6e4(void *self);
extern void func_0208fc48(void *src, int offset, unsigned int size);
extern int func_ov002_02259764(void);
extern int func_ov002_022aeb94(void *p, int a);
extern int func_ov002_022affc0(int *self, int arg1, int arg2, int arg3);
extern char data_ov002_022cc710[];
extern int data_ov002_022d0e4c[];
extern char data_ov002_022d19bc[];

static inline int is_busy(void) { return data_ov002_022d0e4c[53] > 0; }

void func_ov002_022b005c(int *p) {
    int old = p[2];
    int flags;
    int hit;
    int x, y;
    p[2] = -1;
    if ((unsigned int)is_busy() != 0 || data_ov002_022d0e4c[52] != 0) return;
    flags = func_ov002_02259764();
    if (flags == 0) return;
    if (func_02006178() == 0 && func_02006160() == 0) return;
    func_02006110(&x, &y);
    hit = func_ov002_022affc0(p, x, y, flags);
    if (hit < 0) return;
    func_020060f4(&x, &y);
    if (hit != func_ov002_022affc0(p, x, y, flags)) return;
    p[2] = hit;
    if (old != hit) {
        void *task = func_02006bf0(data_ov002_022cc710, 4, 0);
        char *base = func_0201d6e4(task);
        func_0208fc48(base + ((p[2] - 2) << 10), 0x3000, 0x400);
        Task_Invoke(task);
    }
    if (func_02006160() == 0) return;
    func_ov002_022aeb94(data_ov002_022d19bc, hit);
}






