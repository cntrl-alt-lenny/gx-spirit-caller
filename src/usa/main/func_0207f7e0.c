/* func_0207f7e0: store-then-tail-call. *p = x; tail-call
 * func_0207f7b8(p, x).
 */

extern int func_0207f7b8(int *p, int x);

int func_0207f7e0(int *p, int x) {
    *p = x;
    return func_0207f7b8(p, x);
}
