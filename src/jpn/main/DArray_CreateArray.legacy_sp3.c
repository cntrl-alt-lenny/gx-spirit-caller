extern void *GsMem_Alloc(int size);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

extern char data_020ffa7c[];
extern char data_020ffa24[];
extern char data_020ffa84[];
extern char data_020ffa90[];

void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *)) {
    void *obj = GsMem_Alloc(0x18);

    if (obj == 0) {
        Assert_Fail(data_020ffa7c, data_020ffa24, 0, 0x52);
    }
    if (elemSize == 0) {
        Assert_Fail(data_020ffa84, data_020ffa24, 0, 0x53);
    }

    if (count == 0) {
        count = 8;
    }

    *(int *)((char *)obj + 0x0) = 0;
    *(int *)((char *)obj + 0x4) = count;
    *(int *)((char *)obj + 0x8) = elemSize;
    *(int *)((char *)obj + 0xc) = count;
    *(void (**)(void *))((char *)obj + 0x10) = extra;

    if (*(int *)((char *)obj + 0x4) != 0) {
        void *buf = GsMem_Alloc(*(int *)((char *)obj + 0x4) * *(int *)((char *)obj + 0x8));
        *(void **)((char *)obj + 0x14) = buf;
        if (*(void *volatile *)((char *)obj + 0x14) == 0) {
            Assert_Fail(data_020ffa90, data_020ffa24, 0, 0x5e);
        }
    } else {
        *(void **)((char *)obj + 0x14) = 0;
    }

    return obj;
}
