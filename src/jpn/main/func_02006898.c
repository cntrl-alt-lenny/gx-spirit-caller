/* func_02006898: guarded counter-decrement + tail-call. Calls
 * func_0207d21c(arg0); if result != arg2, early-return result;
 * else decrement data->f_18 and tail-call NNS_FndFreeToExpHeap(arg1, arg0).
 */

extern int func_0207d21c(int x);
extern int NNS_FndFreeToExpHeap(int a, int b);

typedef struct {
    char _pad[0x18];
    int  f_18;
} sysw_020068b4_t;

extern sysw_020068b4_t data_02104e3c;

int func_02006898(int a, int b, int c) {
    int r = func_0207d21c(a);
    if (c != r) return r;
    data_02104e3c.f_18--;
    return NNS_FndFreeToExpHeap(b, a);
}
