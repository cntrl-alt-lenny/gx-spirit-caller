extern char *GetSystemWork(void);

void SysWork_SetSecondShipEnabled(unsigned int value) {
    int *slot = (int *)(GetSystemWork() + 0x8f8);
    *slot = (*slot & ~0x800) | ((value << 31) >> 20);
}
