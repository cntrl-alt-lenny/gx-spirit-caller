/* func_020806d0: forwarder. Passes r0-r3 through, plus 5th incoming
 * stack arg, three function addresses, and arg3 again, to func_020807d0. */

extern void func_020807d0(void *a, void *b, int c, int d, int e,
                          void *f, void *g, void *h, int i);
extern void func_02080e58(void);
extern void func_02080bf4(void);
extern void func_02080a1c(void);

void func_020806d0(void *a, void *b, int c, int d, int e) {
    func_020807d0(a, b, c, d, e,
                  (void *)func_02080e58,
                  (void *)func_02080bf4,
                  (void *)func_02080a1c,
                  c);
}
