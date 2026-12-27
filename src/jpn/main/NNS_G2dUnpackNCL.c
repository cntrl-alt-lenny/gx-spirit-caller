typedef struct {
    char _pad[0xc];
    int  f_c;
} state_c_t;

void NNS_G2dUnpackNCL(state_c_t *p) {
    p->f_c += (int)p;
}
