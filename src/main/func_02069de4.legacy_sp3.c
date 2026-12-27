typedef struct {
    char *key;
    int len;
} kv_02069de4_t;

typedef struct {
    char  _0[0x8];
    void *table;
} obj_02069de4_t;

extern void func_0206aacc(obj_02069de4_t *p);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));
extern int GsServerList_CStringSize(signed char *s, int n);
extern char *func_0206b4fc(void *a0, void *a1);
extern void DArray_AppendItem(void *self, void *val);

int func_02069de4(obj_02069de4_t *o, unsigned char *p, int len) {
    kv_02069de4_t kv;
    int i;
    int n;
    int l;

    len--;
    n = *p++;
    if (o->table != 0) {
        func_0206aacc(o);
    }
    o->table = DArray_CreateArray(8, n, 0);
    if (o->table == 0) {
        return 5;
    }
    for (i = 0; i < n; i++) {
        if (len < 2) {
            return 4;
        }
        l = GsServerList_CStringSize((signed char *)(p + 1), len - 1);
        if (l == -1) {
            return 4;
        }
        kv.len = *p;
        kv.key = func_0206b4fc(o, (p + 1));
        DArray_AppendItem(o->table, &kv);
        p += l + 1;
        len -= l + 1;
    }
    return 0;
}
