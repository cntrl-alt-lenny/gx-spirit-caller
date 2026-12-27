typedef struct {
    char _pad[0x40];
    unsigned char b_40;
} state_b40_t;

void NNS_SndPlayerSetInitialVolume(state_b40_t **pp, unsigned char b) {
    state_b40_t *p = *pp;

    if (p != 0) {
        p->b_40 = b;
    }
}
