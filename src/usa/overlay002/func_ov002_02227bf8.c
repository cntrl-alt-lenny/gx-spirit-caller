struct Func02227ce8Data {
    char pad[3308];
    int f3308;
};
extern struct Func02227ce8Data data_ov002_022d008c;
extern int func_ov002_02257564(int a, int b, int c);
extern void func_ov002_021d90f0(int a, int b, int c);

int func_ov002_02227bf8(int a) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = data_ov002_022d008c.f3308 ^ i;
        for (j = 0; j <= 10; j++) {
            if (func_ov002_02257564(a, k, j) != 0) {
                func_ov002_021d90f0(k, j, 1);
            }
        }
    }
    return 0;
}
