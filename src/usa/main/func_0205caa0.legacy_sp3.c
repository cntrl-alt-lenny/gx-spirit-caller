struct Buffer { char *data; int size; int used; };
typedef struct { int status; int pad4; int sock; int result; int pad10[2]; struct Buffer buf; int field24; char queue[4]; } Req;
extern int func_0205ce9c(int *ctx, Req *req);
extern int func_0205cb44(int *ctx, Req *req);
extern int func_0205d0e8(int *ctx, Req *req);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_02100bb0[], data_02100a84[];
int func_0205caa0(int *ctx, Req *req) {
    int ret = 0;
    if (req->status == 0x64)
        func_020a6c60(data_02100bb0, data_02100a84, 0, 0x1d9);
    if (req->status != 0x69) {
        if (req->pad4 != 0)
            ret = func_0205d0e8(ctx, req);
        else
            ret = func_0205ce9c(ctx, req);
    }
    if (ret == 0 && req->status == 0x69)
        ret = func_0205cb44(ctx, req);
    return ret;
}
