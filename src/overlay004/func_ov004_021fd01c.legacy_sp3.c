typedef struct {
    char unk_0[0xa90];
    unsigned char unk_a90;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

void func_ov004_021fd01c(void) {
    data_ov004_02293c6c->unk_a90 = 0xc;
}
