typedef void *(*alloc_02033054_t)(int size, int align);
typedef void (*finish_02033054_t)(void *p);

extern int func_02052b60(void *self);
extern int data_020fe388;

int func_02033000(alloc_02033054_t alloc, finish_02033054_t finish, int unused2) {
    void *p = alloc(0x700, 0x20);
    int x;
    if (p == 0) return -1;
    x = func_02052b60(p);
    data_020fe388 = x;
    finish(p);
    return x;
}
