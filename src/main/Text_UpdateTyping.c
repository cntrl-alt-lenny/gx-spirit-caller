typedef struct Obj Obj;
struct Obj {
    int f0, f4, f8, fc;
    char pad[12];
    unsigned int delay:8, timer:8, size:9, rest:7;
    unsigned int remaining:9, other:9, mode:4, rest20:10;
    int f24;
    signed char *data;
    int f2c;
    void (*callback)(Obj *, signed char *, int, unsigned int, int, unsigned int);
};
int Text_UpdateTyping(Obj *p) {
    int result = 0;
    if (p->data == 0) return 1;
    if (p->timer-- == 0) {
        p->timer = p->delay;
        if (p->callback != 0) {
            p->callback(p, p->data, p->f2c, p->size, p->fc, p->mode);
            p->remaining = p->f8 - p->size;
            if (*p->data == 0) p->data = 0;
        }
    }
    else result = 0;
    return result;
}


