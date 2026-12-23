typedef struct {
    char *data;
    int cap;
    int len;
} StrBuf;

extern void *func_0204537c(void *p, int size);
extern int func_0205ff4c(void *p, char *msg);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_020a7274(void *dst, signed char *src, int count);
extern char data_02100160[];
extern char data_020ffff0[];
extern char data_02100170[];
extern char data_020fffd8[];
extern char data_02100074[];

int func_0205802c(int *ctx, StrBuf *b, signed char *src, int count) {
    int len;
    int cap;
    char *data;
    if (src == 0) {
        func_020a6c60(data_02100160, data_020ffff0, 0, 0x51);
    }
    if (count < 0) {
        func_020a6c60(data_02100170, data_020ffff0, 0, 0x52);
    }
    if (b == 0) {
        func_020a6c60(data_020fffd8, data_020ffff0, 0, 0x53);
    }
    if (src == 0) {
        return 0;
    }
    len = b->len;
    cap = b->cap;
    data = b->data;
    if (cap - len < count) {
        cap += count < 0x800 ? 0x800 : count;
        data = func_0204537c(data, cap + 1);
        if (data == 0) {
            func_0205ff4c(ctx, data_02100074);
            return 1;
        }
    }
    func_020a7274(data + len, src, count);
    data[len + count] = 0;
    b->len += count;
    b->cap = cap;
    b->data = data;
    return 0;
}
