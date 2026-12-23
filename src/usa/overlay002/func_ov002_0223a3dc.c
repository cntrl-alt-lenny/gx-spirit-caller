extern char data_ov002_022d008c[];
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021b9d20(int arg0, int arg1);
extern int func_ov002_021b9d68(int arg0, int arg1);
extern int func_ov002_021b9db0();
extern int func_ov002_021b9dc4();
extern int func_ov002_021b9dd8();
extern void func_ov002_021d90f0(int a, int b, int c);
extern void func_ov002_021d92f0(int a, int b, int c);
extern void func_ov002_021d93bc(int a, int b, int c, int d);
int func_ov002_0223a3dc(int self) {
    int side, j, i, value;
    for (i = 0; i < 2; i++) {
        side = *(int *)(data_ov002_022d008c + 0xcec) ^ i;
        for (j = 0; j <= 10; j++) {
            if (func_ov002_02257564(self, side, j)) {
                value = func_ov002_021b9d20(side, j);
                if (value) func_ov002_021d90f0(side, j, -value);
                value = func_ov002_021b9d68(side, j);
                if (value) func_ov002_021d92f0(side, j, -value);
                value = func_ov002_021b9db0(side, j);
                if (value) func_ov002_021d93bc(side, j, -value, 0x1513);
                value = func_ov002_021b9dc4(side, j);
                if (value) func_ov002_021d93bc(side, j, -value, 0x1a90);
                value = func_ov002_021b9dd8(side, j);
                if (value) func_ov002_021d93bc(side, j, -value, 0x1439);
            }
        }
    }
    return 0;
}


