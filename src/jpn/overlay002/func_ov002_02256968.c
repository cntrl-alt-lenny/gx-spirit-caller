extern char data_ov002_022d008c[];
extern int func_ov002_021b9dec(int a, int b);
extern void func_ov002_021e2ca4(int a, int b, int c, int d);

int func_ov002_02256968(void)
{
    int p;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        p = *(int *)(data_ov002_022d008c + 0xcec) ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021b9dec(p, j) == 0x1744) {
                func_ov002_021e2ca4(p, j, 5, 0);
            }
        }
    }
    return 0;
}
