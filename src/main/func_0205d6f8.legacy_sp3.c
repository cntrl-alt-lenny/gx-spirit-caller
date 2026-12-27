typedef struct {
    void **items;
    void *ctx;
    char pad8[4];
    int (*cb)(void *param1, void *ctx);
    int a2;
} Self02054568;

typedef struct {
    Self02054568 *list;
    int count;
} Pool;

typedef struct {
    int key;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    int x18;
} Entry;

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_0205d6bc(void **pp, int val, void **out);
extern void GsHash_SetItem(Self02054568 *self, void *param1);
extern char data_02100d74[];
extern char data_02100d7c[];

void *func_0205d6f8(char **pp, int key) {
    Pool *pool = (Pool *)(*pp + 0x428);
    void *found;

    if (key <= 0) {
        Assert_Fail(data_02100d74, data_02100d7c, 0, 0x2b5);
    }
    if (key <= 0) {
        return 0;
    }
    if (func_0205d6bc((void **)pp, key, &found) != 0) {
        return found;
    }
    {
        Entry e = {0};

        e.key = key;
        e.x4 = 0;
        e.xc = 0;
        e.x10 = 0;
        e.x18 = 0;
        e.x14 = 0;
        GsHash_SetItem(pool->list, &e);
    }
    pool->count++;
    if (func_0205d6bc((void **)pp, key, &found) != 0) {
        return found;
    }
    return 0;
}
