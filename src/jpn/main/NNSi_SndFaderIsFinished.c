typedef struct {
    char _pad[0x8];
    int  f_8;
    int  f_c;
} state_8_c_t;

int NNSi_SndFaderIsFinished(state_8_c_t *p) {
    return p->f_8 >= p->f_c;
}
