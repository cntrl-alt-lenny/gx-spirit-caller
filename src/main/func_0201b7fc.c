extern char *GetSystemWork(void);

void func_0201b7fc(void) {
    char *state = GetSystemWork();
    *(int *)(state + 0x814) = 0;
    *(int *)(state + 0x8d4) &= ~0xff0000;
    *(int *)(state + 0x900) &= ~0x180000;
    *(int *)(state + 0x900) &= ~0x200000;
}
