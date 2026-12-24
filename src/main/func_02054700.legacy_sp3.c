extern int GsMem_Alloc(int a);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *func_020541b8(int elemSize, int count, int extra);
extern char data_020ffb80[], data_020ffb8c[], data_020ffb94[], data_020ffb9c[], data_020ffba4[], data_020ffbb0[], data_020ffbbc[];
typedef struct {
    void ** items;
    int count;
    int extra;
    int a3;
    int a4;
} Obj;
Obj *func_02054700(int elemSize, int count, int capacity, int a3, int a4, int extra) {
    Obj *obj;
    int i;
    if (a3 == 0) Assert_Fail(data_020ffb94, data_020ffb80, 0, 0x38);
    if (a4 == 0) Assert_Fail(data_020ffb9c, data_020ffb80, 0, 0x39);
    if (elemSize == 0) Assert_Fail(data_020ffba4, data_020ffb80, 0, 0x3a);
    if (count == 0) Assert_Fail(data_020ffbb0, data_020ffb80, 0, 0x3b);
    obj = (Obj *)GsMem_Alloc(0x14);
    if (obj == 0) Assert_Fail(data_020ffb8c, data_020ffb80, 0, 0x3e);
    obj->items = (void **)GsMem_Alloc(count * 4);
    if (obj->items == 0) Assert_Fail(data_020ffbbc, data_020ffb80, 0, 0x41);
    for (i = 0; i < count; i++) {
        obj->items[i] = func_020541b8(elemSize, capacity, extra);
    }
    obj->count = count;
    obj->extra = extra;
    obj->a4 = a4;
    obj->a3 = a3;
    return obj;
}

