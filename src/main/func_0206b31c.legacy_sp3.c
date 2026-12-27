#include <runtime/string.h>

extern char data_02101db0[], data_02101df8[], data_02101e18[], data_02101e28[];
extern int data_0219e3f0;
struct F0206b568;
extern void func_0206b568(struct F0206b568 *self);
extern void *GsServer_GetStringTable(void *ctx);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_0206a314(void *p, int value);
extern int Gs_GetMilliseconds(void);
extern void func_020a9950(unsigned int seed);
extern void func_02055320();

void func_0206b31c(unsigned char *ctx, char *a, char *b, char *c,
                   int arg4, int force, int callback, int arg7) {
    if (ctx == 0)
        Assert_Fail(data_02101e18, data_02101db0, 0, 0x11c);
    if (force == 0 && data_0219e3f0 != 1)
        return;
    *(int *)(ctx + 0) = 1;
    func_0206b568((struct F0206b568 *)ctx);
    GsServer_GetStringTable(ctx);
    strcpy((char *)ctx + 0xc, a);
    strcpy((char *)ctx + 0x30, b);
    strcpy((char *)ctx + 0x54, c);
    *(int *)(ctx + 0x488) = callback;
    *(int *)(ctx + 0x48c) = 0;
    if (callback == 0)
        Assert_Fail(data_02101e28, data_02101db0, 0, 0x132);
    *(int *)(ctx + 0x494) = arg7;
    *(char **)(ctx + 0x498) = data_02101df8;
    *(int *)(ctx + 0x4a0) = 0;
    *(int *)(ctx + 0x4b0) = -1;
    *(int *)(ctx + 0x7c) = 0;
    *(int *)(ctx + 0x80) = 0;
    *(int *)(ctx + 8) = 0;
    *(int *)(ctx + 0x484) = -1;
    *(int *)(ctx + 0x480) = 0;
    *(int *)(ctx + 0x4a4) = 0;
    *(int *)(ctx + 0x4b8) = arg4;
    func_0206a314(ctx, (int)data_02101df8);
    *(int *)(ctx + 0x5cc) = 0;
    func_020a9950(Gs_GetMilliseconds());
    func_02055320();
}
