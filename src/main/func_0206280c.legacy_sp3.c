/* func_0206280c: select on the 4th arg, tail-dispatch (both targets
 * ignore the selector). args r0-r2 pass through untouched. */

extern int func_02062df8(void *p, void *data, int len);
extern int func_02062a20(void *p, void *src, int len);

int func_0206280c(void *p, void *a, int b, int sel) {
    if (sel)
        return func_02062df8(p, a, b);
    return func_02062a20(p, a, b);
}
