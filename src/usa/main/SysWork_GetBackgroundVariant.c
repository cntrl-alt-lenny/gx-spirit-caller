extern char *GetSystemWork(void);

unsigned int SysWork_GetBackgroundVariant(void) {
    int v = *(int *)(GetSystemWork() + 0x8f8);
    return (unsigned int)(v << 10) >> 29;
}
