extern int func_02046948(void);
extern void func_02048040(int a, int b);
extern void func_020492a8(int a, int b);
extern void func_0204ffe0(void *a0, void *a1);
extern void func_0204520c(int a0, int a1);

int func_0204a998(int code) {
    int sub;
    int kind;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = 6;
        sub = -50;
        break;
    case 2:
        kind = 6;
        sub = -60;
        break;
    case 3:
        kind = 6;
        sub = -30;
        break;
    case 4:
        kind = 6;
        sub = -80;
        break;
    case 5:
        kind = 6;
        sub = -20;
        break;
    }
    switch (func_02046948()) {
    case 2:
        func_02048040(kind, sub - 64000);
        break;
    case 4:
        func_020492a8(kind, sub - 74000);
        break;
    case 5:
        func_0204ffe0((void *)kind, (void *)(sub - 84000));
        break;
    default:
        func_0204520c(kind, sub - 94000);
        break;
    }
    return code;
}
