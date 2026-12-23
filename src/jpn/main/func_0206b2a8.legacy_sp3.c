extern char data_02101cd0[], data_02101d18[], data_02101d38[], data_02101d48[];
extern int data_0219e310;
struct F0206b568;
extern void func_0206b4f4(struct F0206b568 *self);
/* Original caller explicitly supplies ctx to this singleton getter. */
extern void *func_02068b94(void *ctx);
extern char *func_020aad04(char *dst, const char *src);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void func_0206a2a0(void *p, int value);
extern int func_020552bc(void);
extern void func_020a985c(void *p);
extern void func_020552ac();

void func_0206b2a8(unsigned char *ctx, char *a, char *b, char *c,
                   int arg4, int force, int callback, int arg7) {
    if (ctx == 0)
        func_020a6c60(data_02101d38, data_02101cd0, 0, 0x11c);
    if (force == 0 && data_0219e310 != 1)
        return;
    *(int *)(ctx + 0) = 1;
    func_0206b4f4((struct F0206b568 *)ctx);
    func_02068b94(ctx);
    func_020aad04((char *)ctx + 0xc, a);
    func_020aad04((char *)ctx + 0x30, b);
    func_020aad04((char *)ctx + 0x54, c);
    *(int *)(ctx + 0x488) = callback;
    *(int *)(ctx + 0x48c) = 0;
    if (callback == 0)
        func_020a6c60(data_02101d48, data_02101cd0, 0, 0x132);
    *(int *)(ctx + 0x494) = arg7;
    *(char **)(ctx + 0x498) = data_02101d18;
    *(int *)(ctx + 0x4a0) = 0;
    *(int *)(ctx + 0x4b0) = -1;
    *(int *)(ctx + 0x7c) = 0;
    *(int *)(ctx + 0x80) = 0;
    *(int *)(ctx + 8) = 0;
    *(int *)(ctx + 0x484) = -1;
    *(int *)(ctx + 0x480) = 0;
    *(int *)(ctx + 0x4a4) = 0;
    *(int *)(ctx + 0x4b8) = arg4;
    func_0206a2a0(ctx, (int)data_02101d18);
    *(int *)(ctx + 0x5cc) = 0;
    func_020a985c((void *)func_020552bc());
    func_020552ac();
}
