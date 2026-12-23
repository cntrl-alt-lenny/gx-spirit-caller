extern int func_ov011_021caafc(int *arg0, int *arg1);
/* The assembly helper reads mode and index, and returns a value in r0. */
extern int func_02018b14(int mode, int index);
extern int func_020139b4(void);
extern void func_ov000_021af4d8(int a, int b, int c);

int func_ov000_021b2734(void) {
    int mode, index;
    int region = func_ov011_021caafc(&mode, &index);
    int first = func_02018b14(mode, index);
    func_ov000_021af4d8(first, region, func_020139b4());
    return 1;
}
