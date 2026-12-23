extern void func_02008bf4(void);
extern void func_02008c68(int a, int b, int c);
extern int func_02008f9c(int a, int b);

int func_020091d8(int which, int a, int b) {
    func_02008bf4();
    switch (which) {
    case 0:
        return func_02008f9c(a, b);
    case 1:
        func_02008c68(1, a, 1);
        return 1;
    }
    return 0;
}
