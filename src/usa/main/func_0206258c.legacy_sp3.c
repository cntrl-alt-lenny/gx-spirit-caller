struct Func02062468Target {
    char pad[12]; int f12; int f16; int f20; int f24; int f28; int f32; int f36;
};
struct S0206238c;
extern int func_02062318(struct S0206238c *a, char *b, int c, int *d);
extern int func_020623f4(void *arg0, struct Func02062468Target **pp, unsigned address, unsigned short port);
extern int func_02064d88(const char *name, unsigned *addr_out, unsigned short *port_out);
extern void func_02062734(void *a0);
extern void func_0206471c(void *self);
extern void func_020552b0(unsigned int p);
int func_0206258c(void *a, struct Func02062468Target **out, const char *name, char *b, int c, int d, int *e, int wait) {
    struct Func02062468Target *p;
    unsigned word;
    unsigned short n;
    int result;
    int done;
    if (!func_02064d88(name, &word, &n) || !word || !n) return 4;
    if (((((word >> 24) & 0xff) | ((word >> 8) & 0xff00) | ((word << 8) & 0xff0000) | ((word << 24) & 0xff000000)) & 0xe0000000) == 0xe0000000) return 4;
    result = func_020623f4(a, &p, word, n);
    if (result) return result;
    p->f32 = d;
    result = func_02062318((struct S0206238c *)p, b, c, e);
    if (result) {
        func_0206471c(p);
        return result;
    }
    if (!wait) {
        if (out) *out = p;
        return 0;
    }
    p->f36++;
    do {
        func_02062734(a);
        done = p->f12 >= 5;
        if (!done) func_020552b0(1);
    } while (!done);
    p->f36--;
    if (p->f12 == 5) *out = p;
    return p->f24;
}




