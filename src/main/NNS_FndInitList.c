typedef struct {
    int            f_0;
    int            f_4;
    unsigned short h_8;
    unsigned short h_a;
} state_4cl_t;

void NNS_FndInitList(state_4cl_t *p, unsigned short v) {
    p->f_0 = 0;
    p->f_4 = 0;
    p->h_8 = 0;
    p->h_a = v;
}
