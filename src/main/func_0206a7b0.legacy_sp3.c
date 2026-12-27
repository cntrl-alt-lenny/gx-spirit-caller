typedef struct { int f0, f4; char *entries; } Context;
typedef struct { int f0, kind; } Entry;
extern void *DArray_GetItem(char *array, int index);
extern int DArray_GetCount(void *array);
extern int GsServerList_CStringSize(signed char *s, int n);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02101dd4[];
extern char data_02101db0[];

int func_0206a7b0(Context *ctx, unsigned char *s, int n) {
    int count = DArray_GetCount(ctx->entries);
    int i;
    for (i = 0; i < count; i++) {
        Entry *entry = DArray_GetItem(ctx->entries, i);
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
                int length = GsServerList_CStringSize((signed char *)s, n);
                if (length == -1) return 0;
                s += length;
                n -= length;
            }
            break;
        }
        default:
            Assert_Fail(data_02101dd4, data_02101db0, 0, 0x317);
            return 0;
        }
        if (n < 0) return 0;
    }
    return 1;
}
