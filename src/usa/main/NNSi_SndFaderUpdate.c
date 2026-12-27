typedef struct {
    char _pad[0x8];
    int  f_8;
    int  f_c;
} state_8_c_t;

void NNSi_SndFaderUpdate(state_8_c_t *p) {
    if (p->f_8 < p->f_c) {
        p->f_8 = p->f_8 + 1;
    }
}
