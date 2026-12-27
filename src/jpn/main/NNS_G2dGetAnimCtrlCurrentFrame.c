typedef struct {
    char _pad[0xc];
    int  f_c;
} inner_18_t;

typedef struct {
    int        f_0;
    char       _pad[0x18 - 0x4];
    inner_18_t *f_18;
} state_diff_t;

unsigned int NNS_G2dGetAnimCtrlCurrentFrame(state_diff_t *p) {
    int diff = p->f_0 - p->f_18->f_c;
    return ((unsigned int)diff << 13) >> 16;
}
