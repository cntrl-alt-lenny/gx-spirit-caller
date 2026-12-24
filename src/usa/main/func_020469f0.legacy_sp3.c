extern unsigned char *gDwcControl;
extern int func_0204f87c(int *a0);
extern int func_0204f924(int *a0);

int func_020469f0(int *out) {
    if (gDwcControl == 0) return 0;
    *out = (int)(gDwcControl + 0x61c);
    if (*(volatile unsigned char *)(gDwcControl + 0x369) == 2 ||
        *(volatile unsigned char *)(gDwcControl + 0x369) == 3) {
        return func_0204f87c(out);
    } else {
        return func_0204f924(out);
    }
}
