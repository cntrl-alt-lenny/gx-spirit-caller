/* func_02052764: same shape as func_02052724 on f_604. */

typedef struct {
    char _pad_0[0x604];
    int  f_604;
} state_604_t;

extern state_604_t *data_0219e30c;

int func_02052764(int v) {
    state_604_t *p = data_0219e30c;
    if (p == 0) return 0;
    p->f_604 = v;
    return 1;
}
