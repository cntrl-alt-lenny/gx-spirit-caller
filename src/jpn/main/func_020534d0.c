/* func_020534d0: 4-arg tail-call w/ arg-shuffle + struct deref.
 * func_02053460(b, c, p->f_24, p).
 */

extern int func_02053460(int a, int b, int c, void *d);

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_02053544_t;

int func_020534d0(state_02053544_t *p, int b, int c) {
    return func_02053460(b, c, p->f_24, p);
}
