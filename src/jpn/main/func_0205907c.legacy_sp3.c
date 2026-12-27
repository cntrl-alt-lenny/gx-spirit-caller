extern int func_020aace8(const char *s);
extern void func_02054a8c(int a0);
extern int func_02054a5c(int lower, int upper);
extern void Gs_EncodeBase64Variant(char *src, signed char *dst, int len, int mode);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern char data_02100434[], data_02100440[], data_02100448[], data_02100450[], data_02100460[], data_0210046c[], data_0219e354[], data_02100478[], data_02100398[], data_02100488[], data_02100494[], data_02100284[];
typedef struct { char pad[0x177]; char key[0x1f]; } Context;
typedef struct { char pad[0x2c2]; char key[0x41]; } Other;
int func_0205907c(Context **owner, Other *other) {
    Context *ctx = *owner;
    char raw[0x1f];
    signed char encoded[0x2d];
    char raw2[0x41];
    signed char encoded2[0x5f];
    unsigned int i, len;
    len = func_020aace8(ctx->key);
    func_02054a8c(0x79707367);
    for (i = 0; i < len; i++) {
        raw[i] = ctx->key[i] ^ (char)func_02054a5c(0, 255);
    }
    raw[i] = 0;
    Gs_EncodeBase64Variant(raw, encoded, len, 1);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100434);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100440);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x144));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100448);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x110));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100450);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, (char *)encoded);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100460);
    Gpi_AppendInt(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x46c));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_0210046c);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_0219e354);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100478);
    Gpi_AppendInt(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x470));
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100398);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x12f));
    if (other->key[0] != 0) {
        unsigned int len2;
        len2 = func_020aace8(other->key);
        func_02054a8c(0x79707367);
        for (i = 0; i < len2; i++) {
            raw2[i] = other->key[i] ^ (char)func_02054a5c(0, 255);
        }
        raw2[i] = 0;
        Gs_EncodeBase64Variant(raw2, encoded2, len2, 1);
        Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100488);
        Gpi_AppendString(owner, (char *)ctx + 0x1f4, (char *)encoded2);
    }
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100494);
    Gpi_AppendString(owner, (char *)ctx + 0x1f4, data_02100284);
    return 0;
}
