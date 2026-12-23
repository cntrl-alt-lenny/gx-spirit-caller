typedef struct {
    int count;
    int capacity;
    int elem_size;
    int grow;
    int _pad10;
    char *data;
} Vec;

extern void *func_0204537c(void *p, int size);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_020ffa90[];
extern char data_020ffa24[];

void func_02054244(Vec *v) {
    v->capacity = v->capacity + v->grow;
    v->data = func_0204537c(v->data, v->capacity * v->elem_size);
    if (v->data == 0) {
        func_020a6c60(data_020ffa90, data_020ffa24, 0, 0x41);
    }
}
