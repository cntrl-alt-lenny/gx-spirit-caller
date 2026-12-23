extern void func_ov002_0228376c(int a, int b, int c, int d);
extern int  func_ov002_022847d0(int a, int b, int c, void *p, int e);
extern char data_ov002_022cd63c[];

int func_ov002_02285ce0(int a, int b, int c, int d) {
    func_ov002_0228376c(a, b, c, d);
    return func_ov002_022847d0(a, b, c, data_ov002_022cd63c, d);
}
