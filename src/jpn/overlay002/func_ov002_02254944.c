extern int func_ov002_021baf88(int id);
extern void func_ov002_021df590(int a, int id);
extern void func_ov002_021df690(int a, int b);

void func_ov002_02254944(int a)
{
    int i;
    int n;

    n = func_ov002_021baf88(0x132c);
    if (n <= 0) {
        return;
    }
    func_ov002_021df590(-1, 0x132c);
    for (i = 0; i < n; i++) {
        func_ov002_021df690(a, 500);
    }
}
