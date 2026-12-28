extern void *GsMem_Alloc(int size);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));
extern char gGsHashFileName[], gGsHashTableAssertText[], gGsHashFnAssertText[], gGsHashCompFnAssertText[], gGsHashElemSizeAssertText[], gGsHashBucketCountAssertText[], gGsHashBucketsAssertText[];
typedef struct {
    void ** items;
    int count;
    void (*extra)(void *);
    int (*a3)(void *, int);
    int (*a4)(void *, void *);
} Obj;
Obj *GsHash_CreateTable(int elemSize, int count, int capacity, int (*a3)(void *, int),
                   int (*a4)(void *, void *), void (*extra)(void *)) {
    Obj *obj;
    int i;
    if (a3 == 0) Assert_Fail(gGsHashFnAssertText, gGsHashFileName, 0, 0x38);
    if (a4 == 0) Assert_Fail(gGsHashCompFnAssertText, gGsHashFileName, 0, 0x39);
    if (elemSize == 0) Assert_Fail(gGsHashElemSizeAssertText, gGsHashFileName, 0, 0x3a);
    if (count == 0) Assert_Fail(gGsHashBucketCountAssertText, gGsHashFileName, 0, 0x3b);
    obj = (Obj *)GsMem_Alloc(0x14);
    if (obj == 0) Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x3e);
    obj->items = (void **)GsMem_Alloc(count * 4);
    if (obj->items == 0) Assert_Fail(gGsHashBucketsAssertText, gGsHashFileName, 0, 0x41);
    for (i = 0; i < count; i++) {
        obj->items[i] = DArray_CreateArray(elemSize, capacity, extra);
    }
    obj->count = count;
    obj->extra = extra;
    obj->a4 = a4;
    obj->a3 = a3;
    return obj;
}

