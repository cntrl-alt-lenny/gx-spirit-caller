/* func_02052784: same shape as func_02052724 on f_600. */

typedef struct {
    char _pad_0[0x600];
    int  f_600;
} state_600_t;

extern state_600_t *data_0219e30c;

int func_02052784(int v) {
    state_600_t *p = data_0219e30c;
    if (p == 0) return 0;
    p->f_600 = v;
    return 1;
}
