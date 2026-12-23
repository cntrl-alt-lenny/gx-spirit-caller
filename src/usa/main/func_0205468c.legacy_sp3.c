extern int func_02045398(int a);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern void *func_02054144(int elemSize, int count, int extra);
extern char data_020ffaa0[], data_020ffaac[], data_020ffab4[], data_020ffabc[], data_020ffac4[], data_020ffad0[], data_020ffadc[];
typedef struct {
    void ** items;
    int count;
    int extra;
    int a3;
    int a4;
} Obj;
Obj *func_0205468c(int elemSize, int count, int capacity, int a3, int a4, int extra) {
    Obj *obj;
    int i;
    if (a3 == 0) func_020a6c60(data_020ffab4, data_020ffaa0, 0, 0x38);
    if (a4 == 0) func_020a6c60(data_020ffabc, data_020ffaa0, 0, 0x39);
    if (elemSize == 0) func_020a6c60(data_020ffac4, data_020ffaa0, 0, 0x3a);
    if (count == 0) func_020a6c60(data_020ffad0, data_020ffaa0, 0, 0x3b);
    obj = (Obj *)func_02045398(0x14);
    if (obj == 0) func_020a6c60(data_020ffaac, data_020ffaa0, 0, 0x3e);
    obj->items = (void **)func_02045398(count * 4);
    if (obj->items == 0) func_020a6c60(data_020ffadc, data_020ffaa0, 0, 0x41);
    for (i = 0; i < count; i++) {
        obj->items[i] = func_02054144(elemSize, capacity, extra);
    }
    obj->count = count;
    obj->extra = extra;
    obj->a4 = a4;
    obj->a3 = a3;
    return obj;
}

