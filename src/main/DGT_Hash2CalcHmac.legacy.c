typedef struct {
    int f0;
    int f4;
    void *buf_a;
    void *buf_b;
    void *fn_a;
    void *fn_b;
    void *fn_c;
} Desc;

extern Desc data_0210268c;
extern void DGT_Hash2GetDigest(void *ctx, unsigned char *out);
extern void DGT_Hash2SetSource(void *ctx, const unsigned char *data, unsigned int len);
extern void DGT_Hash2Reset(void *ctx);
extern void DGTi_Hash2CalcHmac(int a0, int a1, int a2, int a3, int a4, Desc *desc);

void DGT_Hash2CalcHmac(int a0, int a1, int a2, int a3, int a4) {
    char small[0x14];
    Desc desc;
    char large[0x68];
    desc = data_0210268c;
    desc.buf_a = large;
    desc.buf_b = small;
    desc.fn_a = DGT_Hash2Reset;
    desc.fn_b = DGT_Hash2SetSource;
    desc.fn_c = DGT_Hash2GetDigest;
    DGTi_Hash2CalcHmac(a0, a1, a2, a3, a4, &desc);
}
