/* func_020807b8: forwarder. Passes r0-r3 through, plus 5th incoming
 * stack arg, three function addresses, and arg3 again, to func_020808b8. */

extern void func_020808b8(void *a, void *b, int c, int d, int e,
                          void *f, void *g, void *h, int i);
extern void func_02080f40(void);
extern void func_02080cdc(void);
extern void func_02080b04(void);

void func_020807b8(void *a, void *b, int c, int d, int e) {
    func_020808b8(a, b, c, d, e,
                  (void *)func_02080f40,
                  (void *)func_02080cdc,
                  (void *)func_02080b04,
                  c);
}
