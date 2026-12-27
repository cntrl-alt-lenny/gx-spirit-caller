extern int func_020aaddc(const char *s);
extern void func_02054b00(int a0);
extern int func_02054ad0(int lower, int upper);
extern void Gs_EncodeBase64Variant(char *src, signed char *dst, int len, int mode);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern char data_02100514[], data_02100520[], data_02100528[], data_02100530[], data_02100540[], data_0210054c[], data_0219e434[], data_02100558[], data_02100478[], data_02100568[], data_02100574[], data_02100364[];
typedef struct { char pad[0x177]; char key[0x1f]; } Context;
typedef struct { char pad[0x2c2]; char key[0x41]; } Other;
int func_020590f0(Context **owner, Other *other) {
    Context *ctx = *owner;
    char raw[0x1f];
    signed char encoded[0x2d];
    char raw2[0x41];
    signed char encoded2[0x5f];
    unsigned int i, len;
    len = func_020aaddc(ctx->key);
    func_02054b00(0x79707367);
    for (i = 0; i < len; i++) {
        raw[i] = ctx->key[i] ^ (char)func_02054ad0(0, 255);
    }
    raw[i] = 0;
    Gs_EncodeBase64Variant(raw, encoded, len, 1);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100514);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100520);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x144));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100528);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x110));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100530);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, (char *)encoded);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100540);
    Gpi_AppendInt(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x46c));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_0210054c);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_0219e434);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100558);
    Gpi_AppendInt(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x470));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100478);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x12f));
    if (other->key[0] != 0) {
        unsigned int len2;
        len2 = func_020aaddc(other->key);
        func_02054b00(0x79707367);
        for (i = 0; i < len2; i++) {
            raw2[i] = other->key[i] ^ (char)func_02054ad0(0, 255);
        }
        raw2[i] = 0;
        Gs_EncodeBase64Variant(raw2, encoded2, len2, 1);
        Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100568);
        Gpi_AppendString(owner, (char *)ctx + 0x1f4, (char *)encoded2);
    }
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100574);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100364);
    return 0;
}
