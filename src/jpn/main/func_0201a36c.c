extern char *GetSystemWork(void);

void func_0201a36c(void) {
    int *slot = (int *)(GetSystemWork() + 0x8e4);
    *slot &= ~0xff000000;
}
