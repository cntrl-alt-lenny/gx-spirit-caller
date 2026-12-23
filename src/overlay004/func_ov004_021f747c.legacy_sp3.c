struct Rect {
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
};

extern void func_ov004_021f7350(int a, struct Rect *r);
extern int func_ov004_021ffbe4(struct Rect *r);
extern int func_ov004_021ffc50(struct Rect *r);

int func_ov004_021f747c(void)
{
    struct Rect r;
    int i;

    func_ov004_021f7350(1, &r);
    if (func_ov004_021ffbe4(&r)) {
        return 1;
    }
    for (i = 2; i <= 3; i++) {
        func_ov004_021f7350(i, &r);
        if (func_ov004_021ffbe4(&r)) {
            return i;
        }
    }
    func_ov004_021f7350(4, &r);
    return func_ov004_021ffc50(&r) ? 4 : 0;
}
