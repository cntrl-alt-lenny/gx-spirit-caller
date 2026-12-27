typedef struct {
    unsigned short  h_0;
    char           _pad[0x2];
    char           *p_4;
} state_arr_t;

void *NNS_G2dGetAnimSequenceByIdx(void *bank, unsigned int index) {
    state_arr_t *p = bank;

    if (p->h_0 > index) {
        return p->p_4 + index * 16;
    }
    return 0;
}
