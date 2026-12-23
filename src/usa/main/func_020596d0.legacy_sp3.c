typedef struct { char pad0[0x10c]; int mode; char name[0x1f]; char text[0x15]; char path[0x33]; char extra[0x1f]; char pad1[0x42]; int state; } Owner;
typedef struct { int f0, f4, active, fc, f10, f14, id, status; void *next; } Node;
extern int func_02045398(int a);
extern char *func_02055224(char *str);
extern int func_02056520(Owner **pp);
extern int func_02056034(Owner **pp, int wait);
extern void func_02058654(Owner **pp, int flag);
extern int func_02059928(Owner **pp, Node *node);
extern int func_0205bdec(void *obj, int a1, int a2, void **out, int a4, int a5, int a6);
extern int func_0205bea4(Owner **pp, Node *node);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0206043c(char *dst, char *src, int n);
extern void *func_020a72e0(void *dst, int value, int size);
extern char data_021004dc[], data_021004f0[], data_02100424[];
int func_020596d0(Owner **pp, char *name, char *text, char *path, char *extra, char *a, char *b, char *c, int mode, int flag, int active, int callback, int arg) {
    Owner *ctx = *pp;
    char *buf;
    Node *node;
    int result;
    if (ctx->state == 4) {
        result = func_02056520(pp);
        if (result != 0) return result;
    }
    if (ctx->state != 0) {
        func_0205ff4c(pp, data_021004dc);
        return 2;
    }
    switch (mode) {
    case 1: ctx->mode = 1; break;
    case 0: ctx->mode = 0; break;
    default: func_0205ff4c(pp, data_021004f0); return 2;
    }
    ctx->mode = 1;
    func_0206043c(ctx->name, name, 0x1f);
    func_0206043c(ctx->text, text, 0x15);
    func_0206043c(ctx->path, path, 0x33);
    func_0206043c(ctx->extra, extra, 0x1f);
    func_02055224(ctx->path);
    buf = (char *)func_02045398(0x308);
    if (buf == 0) { func_0205ff4c(pp, data_02100424); return 1; }
    func_020a72e0(buf, 0, 0x308);
    *(int *)(buf + 0x304) = flag;
    if (*(signed char *)a != 0 && *(signed char *)b != 0) {
        func_0206043c(buf + 0xc2, a, 0x100);
        func_0206043c(buf + 0x1c2, b, 0x100);
    }
    if (c != 0) func_0206043c(buf + 0x2c2, c, 0x41);
    result = func_0205bdec(pp, 0, (int)buf, (void **)&node, active, callback, arg);
    if (result != 0) return result;
    result = func_02059928(pp, node);
    if (result != 0) {
        node->status = result;
        func_0205bea4(pp, node);
        func_02058654(pp, 0);
        return result;
    }
    if (node->active != 0) {
        result = func_02056034(pp, node->id);
        if (result != 0) return result;
    }
    return 0;
}

