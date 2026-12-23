extern char *GetSystemWork(void);
extern int func_020190ec(void);
extern int func_020139b4(void);
extern int func_02019124(void);

int func_0201a4dc(void) {
    char *r4 = GetSystemWork();
    if (func_020190ec() != 0) {
        if (func_020139b4() < 2)
            return 1;
    } else {
        if (func_02019124() < 0xa8)
            return 2;
    }
    if ((unsigned int)((unsigned int)*(int *)(r4 + 0x900) << 7) >> 0x1f)
        return 3;
    return 0;
}
