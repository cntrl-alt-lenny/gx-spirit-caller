typedef unsigned int u32;
typedef void **(*AllocFn)(int, void *);
typedef void (*FreeFn)(int, int *, int);
typedef struct Config {
    u32 flag, a, b, c, d, e;
    void **(*alloc)(void *);
    void (*free)(void *);
    u32 size, unused24, unused28, unused2c, x, y;
} Config;
typedef struct Input {
    u32 unused;
    AllocFn alloc;
    FreeFn free;
    u32 flag, a, b, c, d, e, unused24, unused28, x, y;
} Input;
extern Config data_0219eca4;
extern AllocFn data_0219ec78;
extern FreeFn data_0219ec74;
extern int func_0206bcbc(void *param0);
extern void **func_0206e90c(void *p);
extern void func_0206e8cc(void *p);
int func_0206e748(Input *p) {
    u32 v;
    data_0219eca4.flag = p->flag == 1;
    v = p->a;
    data_0219eca4.a = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    v = p->b;
    data_0219eca4.b = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    v = p->c;
    data_0219eca4.c = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    v = p->d;
    data_0219eca4.d = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    v = p->e;
    data_0219eca4.e = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    data_0219eca4.alloc = func_0206e90c;
    data_0219eca4.free = func_0206e8cc;
    data_0219ec78 = p->alloc;
    data_0219ec74 = p->free;
    data_0219eca4.size = 0x40;
    data_0219eca4.x = p->x;
    data_0219eca4.y = p->y;
    return func_0206bcbc(&data_0219eca4);
}
