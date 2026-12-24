typedef struct {
    char *data;
    int cap;
    int len;
} StrBuf;

extern void *func_0204537c(void *p, int size);
extern void func_0205ff4c(void *p, char *msg);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_020fffd8[];
extern char data_020ffff0[];
extern char data_02100074[];

int func_02058134(void *ctx, StrBuf *b, char c) {
    int len;
    int cap;
    char *data;

    if (b == 0) {
        func_020a6c60(data_020fffd8, data_020ffff0, 0, 0x25);
    }
    len = b->len;
    cap = b->cap;
    data = b->data;
    if (cap == len) {
        cap += 0x800;
        data = func_0204537c(data, cap + 1);
        if (data == 0) {
            func_0205ff4c(ctx, data_02100074);
            return 1;
        }
    }
    data[len] = c;
    data[len + 1] = 0;
    b->len++;
    b->cap = cap;
    b->data = data;
    return 0;
}
