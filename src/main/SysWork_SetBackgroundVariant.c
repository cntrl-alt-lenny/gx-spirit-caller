extern char *GetSystemWork(void);

void SysWork_SetBackgroundVariant(unsigned int value) {
    int *slot = (int *)(GetSystemWork() + 0x8f8);
    *slot = (*slot & ~0x380000) | ((value << 29) >> 10);
}
