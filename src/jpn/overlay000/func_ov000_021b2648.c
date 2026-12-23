extern int func_ov011_021caa38(int *arg0, int *arg1);
/* The assembly helper reads mode and index, and returns a value in r0. */
extern int func_02018ae0(int mode, int index);
extern int func_02013980(void);
extern void func_ov000_021af3ec(int a, int b, int c);

int func_ov000_021b2648(void) {
    int mode, index;
    int region = func_ov011_021caa38(&mode, &index);
    int first = func_02018ae0(mode, index);
    func_ov000_021af3ec(first, region, func_02013980());
    return 1;
}
