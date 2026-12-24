extern int data_ov002_022d0e4c[];
extern char data_ov002_022d19bc[];
extern void func_02006110(int *, int *);
extern int func_ov002_022ae2f4(void *, int, int);

int func_ov002_022a8558(int unused0)
{
    int x;
    int y;

    if (data_ov002_022d0e4c[0xd0 / 4] == 1) {
        func_02006110(&x, &y);
        if (func_ov002_022ae2f4(data_ov002_022d19bc, x, y) >= 0) {
            return 0;
        }
    }
    return 1;
}
