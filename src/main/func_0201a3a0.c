extern char *GetSystemWork(void);

void func_0201a3a0(void) {
    int *slot = (int *)(GetSystemWork() + 0x8e4);
    *slot &= ~0xff000000;
}
