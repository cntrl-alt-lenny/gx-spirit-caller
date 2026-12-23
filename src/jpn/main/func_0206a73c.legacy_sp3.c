typedef struct { int f0, f4; char *entries; } Context;
typedef struct { int f0, kind; } Entry;
extern void *func_0205405c(char *s, int index);
extern int func_020540cc(void *p);
extern int func_0206b3d8(signed char *s, int n);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_02101cf4[];
extern char data_02101cd0[];

int func_0206a73c(Context *ctx, unsigned char *s, int n) {
    int count = func_020540cc(ctx->entries);
    int i;
    for (i = 0; i < count; i++) {
        Entry *entry = func_0205405c(ctx->entries, i);
        switch (entry->kind) {
        case 1:
            s += 1;
            n -= 1;
            break;
        case 2:
            s += 2;
            n -= 2;
            break;
        case 0: {
            int c;
            if (n < 1) return 0;
            c = *s++;
            n--;
            if (c == 0xff) {
                int length = func_0206b3d8((signed char *)s, n);
                if (length == -1) return 0;
                s += length;
                n -= length;
            }
            break;
        }
        default:
            func_020a6c60(data_02101cf4, data_02101cd0, 0, 0x317);
            return 0;
        }
        if (n < 0) return 0;
    }
    return 1;
}
