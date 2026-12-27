typedef struct {
    char _pad[0x41];
    unsigned char b_41;
} state_b41_t;

void NNS_SndPlayerSetVolume(state_b41_t **pp, int b) {
    state_b41_t *p = *pp;

    if (p != 0) {
        p->b_41 = b;
    }
}
