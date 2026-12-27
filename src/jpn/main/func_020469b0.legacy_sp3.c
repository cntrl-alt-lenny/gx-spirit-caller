/* Pass the array that func_020469f0 stored in "out", and the count it returned, to func_020465b0. */

extern void *gDwcControl;      /* tested for NULL only */
extern int   func_020469f0(void **out);
extern int   func_020465b0(void *arr, int count);

int func_020469b0(void) {
    void *out;
    if (gDwcControl == 0) return 0;
    {
        int r = func_020469f0(&out);
        return func_020465b0(out, r);
    }
}
