typedef struct {
    char *a;
    char *b;
} key_02068b54_t;

typedef struct {
    char _0[0x18];
    void *table;
} rec_02068b54_t;

extern char *func_0206b488(void *a0, void *a1);
extern void GsHash_SetItem(void *self, key_02068b54_t *key);

void GsServer_SetStringField(rec_02068b54_t *rec, void *name, void *value) {
    key_02068b54_t kv;

    kv.a = func_0206b488(0, name);
    kv.b = func_0206b488(0, value);
    GsHash_SetItem(rec->table, &kv);
}
