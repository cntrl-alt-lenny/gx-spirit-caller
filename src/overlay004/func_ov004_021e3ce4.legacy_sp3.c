extern unsigned char data_ov004_02208ff0[][2];
extern void **data_ov004_02293b10;
extern void func_ov004_021e3bb8(void);
extern void *func_ov004_021fe7a8(int a, int b, int c);
extern void func_ov004_021fe1b0(void *obj, int idx, int prio);
extern void func_ov004_021fe224(void *obj, int idx, int x, int y);

void func_ov004_021e3ce4(int type, int x0, int x1, int y)
{
    int i;

    func_ov004_021e3bb8();
    for (i = 0; i < 2; i++) {
        data_ov004_02293b10[i] = func_ov004_021fe7a8(0, data_ov004_02208ff0[type][i], 1);
        func_ov004_021fe1b0(data_ov004_02293b10[i], -1, 1);
    }
    func_ov004_021fe224(data_ov004_02293b10[0], -1, x0, y);
    func_ov004_021fe224(data_ov004_02293b10[1], -1, x1, y);
}
