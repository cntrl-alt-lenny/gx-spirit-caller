extern void func_02094410(int a, void *b, int c);
extern void *func_0208e118(void);
extern void *func_0208e0c4(void);
extern void func_02005ec4(void);
extern int func_ov009_021aabe4(int *, int, int);
extern char data_ov009_021adaec[];
extern unsigned int data_02104e6c[];
extern unsigned int data_ov009_021adb74[];
int func_ov009_021aa3c8(int *o, unsigned int mode) {
    func_02094410(0, data_ov009_021adaec, 0x28);
    func_02094410(0, func_0208e118(), 0x400);
    func_02094410(0, func_0208e0c4(), 0x400);
    o[0] = 0;
    o[6] = 0;
    switch (mode) {
    case 0:
        if (data_02104e6c[0x298] >= data_ov009_021adb74[0]) {
            func_ov009_021aabe4(o, 1, 9);
        } else {
            func_ov009_021aabe4(o, 0, 10);
            o[6] = 1;
        }
        break;
    case 1:
        func_ov009_021aabe4(o, 0, 11);
        break;
    case 2:
        func_ov009_021aabe4(o, 2, 2);
        break;
    case 3:
        func_ov009_021aabe4(o, 0, 12);
        break;
    }
    func_02005ec4();
    return 1;
}
