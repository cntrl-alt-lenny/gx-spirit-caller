extern unsigned char *gDwcControl;
extern int func_0204f8f0(int *out);
extern int func_0204f998(int *a0);

int func_02046a5c(int *out) {
    if (gDwcControl == 0) return 0;
    *out = (int)(gDwcControl + 0x624);
    if (*(volatile unsigned char *)(gDwcControl + 0x369) == 2 ||
        *(volatile unsigned char *)(gDwcControl + 0x369) == 3) {
        return func_0204f8f0(out);
    } else {
        return func_0204f998(out);
    }
}
