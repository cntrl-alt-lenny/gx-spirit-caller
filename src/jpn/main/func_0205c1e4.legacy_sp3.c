#include <runtime/stdio.h>

extern char data_02100a74[], data_02100a84[], data_02100a94[], data_02100a90[];
extern void Assert_Fail(int expr, int file, int func, int line);
extern int func_020aace8(const char *s);
extern int func_02057cb8(int a, int b, int c);
extern int Gs_GetSeconds(int *out);
extern int func_02057ce8(int ctx, int b, int data, int size);
extern int func_02057dec(void *, void *, int);
typedef struct { char pad[0x10]; int timer; } Node;
int func_0205c1e4(void *ctx, Node *node, const char *s, int len) {
    char buf[32];
    int result;
    if (node == 0) Assert_Fail((int)data_02100a74, (int)data_02100a84, 0, 0x389);
    if (s == 0) s = data_02100a90;
    if (len == -1) len = func_020aace8(s);
    sprintf(buf, data_02100a94, len);
    result = func_02057cb8((int)ctx, (int)node, (int)buf);
    if (result != 0) return result;
    result = func_02057ce8((int)ctx, (int)node, (int)s, len);
    if (result != 0) return result;
    result = func_02057dec(ctx, node, 0);
    if (result != 0) return result;
    node->timer = Gs_GetSeconds(0) + 0x12c;
    return 0;
}
