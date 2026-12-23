extern char data_02100a74[], data_02100a84[], data_02100a94[], data_02100a90[];
extern void func_020a6c60(int a, int b, int c, int d);
extern int func_020aace8(const char *s);
extern int func_020a9698(char *out, const char *fmt, ...);
/* The original consumes r0 from these wrappers despite their void C definitions. */
extern int func_02057cb8(int a, int b, int c);
extern int func_02054b28(int *out);
extern int func_02057ce8(int a, int b, int c, int len);
/* This caller passes three arguments, fewer than the four-argument C definition. */
extern int func_02057dec();
typedef struct { char pad[0x10]; int timer; } Node;
int func_0205c1e4(void *ctx, Node *node, const char *s, int len) {
    char buf[32];
    int result;
    if (node == 0) func_020a6c60((int)data_02100a74, (int)data_02100a84, 0, 0x389);
    if (s == 0) s = data_02100a90;
    if (len == -1) len = func_020aace8(s);
    func_020a9698(buf, data_02100a94, len);
    result = func_02057cb8((int)ctx, (int)node, (int)buf);
    if (result != 0) return result;
    result = func_02057ce8((int)ctx, (int)node, (int)s, len);
    if (result != 0) return result;
    result = func_02057dec(ctx, node, 0);
    if (result != 0) return result;
    node->timer = func_02054b28(0) + 0x12c;
    return 0;
}
