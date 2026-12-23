extern int func_0202de48(int a);
extern int func_02030068(int a);

int func_02030538(int a) {
    switch (func_0202de48(a)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    return func_02030068(a) > 0;
}
