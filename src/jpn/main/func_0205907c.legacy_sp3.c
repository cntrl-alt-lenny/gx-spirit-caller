extern int func_020aace8(const char *s);
extern void func_02054a8c(int a0);
extern int func_02054a5c(int low, int high);
extern void func_02054880(char *src, signed char *dst, int len, int mode);
extern int func_02057ffc(void *ctx, void *buf, char *s);
extern void func_02057fc4(void *a0, void *a1, int unused2);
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
    func_02054880(raw, encoded, len, 1);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100434);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100440);
    func_02057ffc(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x144));
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100448);
    func_02057ffc(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x110));
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100450);
    func_02057ffc(owner, (char *)ctx + 0x1f4, (char *)encoded);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100460);
    func_02057fc4(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x46c));
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_0210046c);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_0219e354);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100478);
    func_02057fc4(owner, (char *)ctx + 0x1f4, *(int *)((char *)ctx + 0x470));
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100398);
    func_02057ffc(owner, (char *)ctx + 0x1f4, ((char *)ctx + 0x12f));
    if (other->key[0] != 0) {
        unsigned int len2;
        len2 = func_020aace8(other->key);
        func_02054a8c(0x79707367);
        for (i = 0; i < len2; i++) {
            raw2[i] = other->key[i] ^ (char)func_02054a5c(0, 255);
        }
        raw2[i] = 0;
        func_02054880(raw2, encoded2, len2, 1);
        func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100488);
        func_02057ffc(owner, (char *)ctx + 0x1f4, (char *)encoded2);
    }
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100494);
    func_02057ffc(owner, (char *)ctx + 0x1f4, data_02100284);
    return 0;
}
