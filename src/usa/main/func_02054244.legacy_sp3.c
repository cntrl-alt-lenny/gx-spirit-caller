typedef struct {
    int count;
    int capacity;
    int elem_size;
    int grow;
    int _pad10;
    char *data;
} Vec;

extern void *GsMem_ResizeBlock(void *p, int size);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_020ffa90[];
extern char data_020ffa24[];

void func_02054244(Vec *v) {
    v->capacity = v->capacity + v->grow;
    v->data = GsMem_ResizeBlock(v->data, v->capacity * v->elem_size);
    if (v->data == 0) {
        Assert_Fail(data_020ffa90, data_020ffa24, 0, 0x41);
    }
}
