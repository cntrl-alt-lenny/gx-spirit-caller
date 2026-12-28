typedef struct {
    int f0;
    int f4;
    void *buf_a;
    void *buf_b;
    void *fn_a;
    void *fn_b;
    void *fn_c;
} Desc;

extern Desc gDgtHash2HmacTemplate;
extern void DGT_Hash2GetDigest(void *ctx, unsigned char *out);
extern void DGT_Hash2SetSource(void *ctx, const unsigned char *data, unsigned int len);
extern void DGT_Hash2Reset(void *ctx);
extern void DGTi_Hash2CalcHmac(int out, int msg, int msglen, int key, int keylen, Desc *desc);

void DGT_Hash2CalcHmac(int output, int data, int size, int key, int keySize) {
    char small[0x14];
    Desc desc;
    char large[0x68];
    desc = gDgtHash2HmacTemplate;
    desc.buf_a = large;
    desc.buf_b = small;
    desc.fn_a = DGT_Hash2Reset;
    desc.fn_b = DGT_Hash2SetSource;
    desc.fn_c = DGT_Hash2GetDigest;
    DGTi_Hash2CalcHmac(output, data, size, key, keySize, &desc);
}
