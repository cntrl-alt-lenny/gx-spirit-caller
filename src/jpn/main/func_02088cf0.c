extern int data_021a5124;
extern int data_021a5128;
extern char data_021a512c[];
extern char data_021a514c[];
extern char data_021a5260[];
extern void *data_021a5720;

extern void func_02088538(void);
extern void func_0209252c(void *a, void *b, int n);
extern void func_02091c3c(void *thr, void *entry, int arg, void *stack, int size, int prio);
extern void func_020918f0(void *thr);

void func_02088cf0(int prio)
{
    if (data_021a5124 != 0) {
        return;
    }
    data_021a5128 = 0;
    func_0209252c(data_021a512c, data_021a514c, 8);
    func_02091c3c(data_021a5260, func_02088538, 0, &data_021a5720, 0x400, prio);
    data_021a5124 = 1;
    func_020918f0(data_021a5260);
}
