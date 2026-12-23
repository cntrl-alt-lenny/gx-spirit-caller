extern int func_ov004_021fe470(void *obj);
extern void func_ov004_021fe178(void *obj, int idx, int *x, int *y);
extern void func_ov004_021fe3b8(void *obj, int idx, int attr, int flag);

void func_ov004_021fa2c8(void *obj, int top)
{
    int x;
    int y;
    int count;
    int i;
    int attr;

    count = func_ov004_021fe470(obj);
    for (i = 0; i < count; i++) {
        func_ov004_021fe178(obj, i, &x, &y);
        if (y >= top && y < 0xc0) {
            attr = 0;
        } else {
            attr = 0x200;
        }
        func_ov004_021fe3b8(obj, i, attr, 0);
    }
}
