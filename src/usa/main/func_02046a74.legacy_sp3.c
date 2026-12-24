extern char *gDwcControl;
extern int func_0204f9b0(void);
extern int func_0204f9dc(void);

int func_02046a74(void) {
    if (gDwcControl == 0) {
        return 0;
    }
    if (*(volatile unsigned char *)(gDwcControl + 0x369) == 2) {
        goto d4;
    }
    if (*(volatile unsigned char *)(gDwcControl + 0x369) != 3) {
        goto e0;
    }
d4:
    return func_0204f9b0() + 1;
e0:
    return func_0204f9dc() + 1;
}
