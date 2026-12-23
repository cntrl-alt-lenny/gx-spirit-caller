typedef struct {
    char unk_0[0xa90];
    unsigned char unk_a90;
    unsigned char unk_a91;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

void func_ov004_021fd534(unsigned char *state, unsigned char *changed) {
    *state = data_ov004_02293c6c->unk_a90;
    if (data_ov004_02293c6c->unk_a90 != data_ov004_02293c6c->unk_a91) {
        *changed = 1;
    } else {
        *changed = 0;
    }
    data_ov004_02293c6c->unk_a91 = data_ov004_02293c6c->unk_a90;
}
