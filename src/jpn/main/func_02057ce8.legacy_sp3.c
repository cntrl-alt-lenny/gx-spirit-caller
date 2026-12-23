extern int func_020540cc(void *p);
extern int func_02057ec8(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name);
extern int func_0205802c(void *ctx, void *buf, int data, int size);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_021000ec[], data_020ffff0[], data_02100110[];
struct Buffer { int data, size, used; };
struct State { int pad[2]; int sock; int pad2[7]; struct Buffer buf; void *obj; };
int func_02057ce8(void *ctx, struct State *s, int data, int size) {
    int total, result, done, count;
    if (!s->buf.data) func_020a6c60(data_021000ec, data_020ffff0, 0, 0xfb);
    total = 0;
    if (size == 0) return 0;
    if (s->buf.used - (int)s->obj == 0 && func_020540cc(*(void **)((char *)s + 0x38)) == 0) {
        do {
            result = func_02057ec8(ctx, s->sock, (const void *)(data + total), size, &done, &count, data_02100110);
            if (result != 0) return result;
            if (count != 0) { total += count; size -= count; }
        } while (count != 0 && size != 0);
    }
    if (size != 0) {
        result = func_0205802c(ctx, &s->buf, data + total, size);
        if (result != 0) return result;
    }
    return 0;
}
