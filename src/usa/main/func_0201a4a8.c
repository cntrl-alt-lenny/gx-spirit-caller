extern char *GetSystemWork(void);
extern int func_020190b8(void);
extern int func_02013980(void);
extern int func_020190f0(void);

int func_0201a4a8(void) {
    char *r4 = GetSystemWork();
    if (func_020190b8() != 0) {
        if (func_02013980() < 2)
            return 1;
    } else {
        if (func_020190f0() < 0xa8)
            return 2;
    }
    if ((unsigned int)((unsigned int)*(int *)(r4 + 0x900) << 7) >> 0x1f)
        return 3;
    return 0;
}
