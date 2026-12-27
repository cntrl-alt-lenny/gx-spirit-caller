#include <runtime/stdio.h>

extern char data_02100b54[], data_02100b64[], data_02100b74[], data_02100b70[];
extern void Assert_Fail(int expr, int file, int func, int line);
extern int func_020aaddc(const char *s);
extern int func_02057d2c(int a, int b, int c);
extern int Gs_GetSeconds(int *out);
extern int func_02057d5c(int ctx, int b, int data, int size);
extern int func_02057e60(void *, void *, int);
typedef struct { char pad[0x10]; int timer; } Node;
int func_0205c258(void *ctx, Node *node, const char *s, int len) {
    char buf[32];
    int result;
    if (node == 0) Assert_Fail((int)data_02100b54, (int)data_02100b64, 0, 0x389);
    if (s == 0) s = data_02100b70;
    if (len == -1) len = func_020aaddc(s);
    sprintf(buf, data_02100b74, len);
    result = func_02057d2c((int)ctx, (int)node, (int)buf);
    if (result != 0) return result;
    result = func_02057d5c((int)ctx, (int)node, (int)s, len);
    if (result != 0) return result;
    result = func_02057e60(ctx, node, 0);
    if (result != 0) return result;
    node->timer = Gs_GetSeconds(0) + 0x12c;
    return 0;
}
