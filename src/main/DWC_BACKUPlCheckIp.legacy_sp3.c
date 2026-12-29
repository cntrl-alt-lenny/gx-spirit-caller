extern int DWC_BACKUPlCheckAddress(unsigned char *p);
extern void MI_CpuCopyBytes(const void *src, void *dst, int n);

int DWC_BACKUPlCheckIp(const void *a, const void *b) {
    unsigned int x;
    unsigned int y;
    if (DWC_BACKUPlCheckAddress((unsigned char *)a) == 0) {
        return 0;
    }
    MI_CpuCopyBytes(a, &x, 4);
    MI_CpuCopyBytes(b, &y, 4);
    if ((x | y) == 0xfffffffe) {
        return 0;
    }
    return (x & ~y) != 0;
}
