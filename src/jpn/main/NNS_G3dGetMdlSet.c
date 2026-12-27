typedef struct {
    char           _pad[0xc];
    unsigned short h_c;
} state_chain_t;

void *NNS_G3dGetMdlSet(state_chain_t *p) {
    unsigned short off = p->h_c;
    int delta = *(int *)((char *)p + off);
    return (char *)p + delta;
}
