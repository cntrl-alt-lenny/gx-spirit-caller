extern char *GetSystemWork(void);
extern void Copy32(void *dest, void *src, int len);
extern void func_0201bddc(char *a);

int func_0201bea8(char *a) {
    char *w = GetSystemWork();
    Copy32(w + 0x810, a, 0x20);
    *(int *)(w + 0x8e0) |= 2;
    func_0201bddc(a);
    *(int *)(w + 0x8e0) &= ~2;
    return !(*(int *)(a + 8) == 0 && *(int *)(a + 0x10) == 0);
}
