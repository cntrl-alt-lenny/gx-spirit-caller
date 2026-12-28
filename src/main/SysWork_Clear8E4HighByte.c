extern char *GetSystemWork(void);

void SysWork_Clear8E4HighByte(void) {
    int *slot = (int *)(GetSystemWork() + 0x8e4);
    *slot &= ~0xff000000;
}
