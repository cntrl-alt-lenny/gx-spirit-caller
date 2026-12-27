extern char *DwcMatch_GetWork(void);
extern int *func_02046770(int id, int count);
extern void func_0206255c(int a);
extern int func_0204fc38(int key, int count);

int func_0204bdc4(int a0) {
    char *h = DwcMatch_GetWork();
    *(int *)(h + 0x20c) = a0;
    h = DwcMatch_GetWork();
    int b = *(unsigned char *)(h + 0xd) + 1;
    int *p = func_02046770(a0, b);
    if (p != 0) {
        h = DwcMatch_GetWork();
        *(unsigned char *)(h + 0x1a8) = 2;
        func_0206255c(*p);
        h = DwcMatch_GetWork();
        *(unsigned char *)(h + 0x1a8) = 0;
        return 1;
    }
    h = DwcMatch_GetWork();
    b = *(unsigned char *)(h + 0xd) + 1;
    func_0204fc38(a0, b);
    return 0;
}
