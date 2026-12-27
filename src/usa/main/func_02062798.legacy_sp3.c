/* func_02062798: select on the 4th arg, tail-dispatch (both targets
 * ignore the selector). args r0-r2 pass through untouched. */

extern int func_02062d84(void *p, void *data, int len);
extern int func_020629ac(void *p, void *src, int len);

int func_02062798(void *p, void *a, int b, int sel) {
    if (sel)
        return func_02062d84(p, a, b);
    return func_020629ac(p, a, b);
}
