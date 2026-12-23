extern char *GetSystemWork(void);
extern int func_02019124(void);
extern int func_0201b7e0(char *a);

int func_0201bbc8(char *a) {
    char *r5 = GetSystemWork();
    int r;
    if (*(int *)(a + 8) == 0 && *(int *)(r5 + 0x918) == 0 &&
        func_02019124() == 0xff &&
        ((unsigned int)((unsigned int)*(int *)(r5 + 0x900) << 7) >> 0x1f) == 0) {
        r = func_0201b7e0(a);
        if (r == 2 || r == 5 || r == 7) {
            *(int *)(a + 0x10) |= 0x2000;
            return 1;
        }
    }
    return 0;
}
