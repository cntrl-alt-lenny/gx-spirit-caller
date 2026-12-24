extern void func_ov002_0228376c(int a);
extern int  func_ov002_022847d0(int a, int b, int c, void *p, int e);
extern char data_ov002_022cd63c[];

int Ov002_AiChooseAttackTarget(int a, int b, int c, int d) {
    func_ov002_0228376c(a);
    return func_ov002_022847d0(a, b, c, data_ov002_022cd63c, d);
}
