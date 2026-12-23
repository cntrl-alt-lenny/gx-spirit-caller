typedef struct Obj { int id; char first[64]; char second[64]; char bytes[4]; int f88,f8c,f90,f94,f98,f9c,fa0,fa4,fa8,fac,fb0,fb4,fb8,fbc,fc0,fc4,fc8,fcc,fd0,fd4; int slots[10]; int f100,f104; short f108,pad; int f10c; } Obj;
extern char data_02101504[];
extern char data_021016f0[];
extern int data_0219ea8c;
extern signed char data_0219eaa4[];
extern int func_02045398(int a);
extern int func_020552bc(void);
extern void func_020a985c(void *p);
extern char *func_020aad04(char *dst, const char *src);
extern int func_020a9828(void);
extern void func_02067194(void);
extern int func_020a9698(char *dst, const char *fmt, ...);
extern int func_020670e0(int arg0, int b, void *cptr, int *d);

int func_02067610(Obj *arg, int b, int c, char *d, char *e, int f, int g, int h, int i, int j, int k, int l, int m, int n) {
    char buf[64];
    int idx;
    int flag;
    int result;
    Obj *self = arg;
    if (self == 0) self = (Obj *)data_02101504;
    else {
        *(int *)self = func_02045398(0x110);
        self = *(Obj **)self;
    }
    func_020a985c((void *)func_020552bc());
    func_020aad04(self->first, d);
    func_020aad04(self->second, e);
    self->fc0 = c;
    self->fac = 0;
    self->fb0 = 0;
    self->id = b;
    self->fb8 = 1;
    self->f10c = n;
    self->f88 = h;
    self->f8c = i;
    self->f90 = j;
    self->f94 = k;
    self->f98 = l;
    self->f9c = m;
    self->fa0 = 0;
    self->fa4 = 0;
    self->fd4 = 0;
    self->fbc = f;
    self->fc4 = 0;
    self->fc8 = g;
    self->f104 = 0;
    self->f108 = 0;
    self->fa8 = 0;
    self->fb4 = 0;
    for (idx = 0; idx < 4; idx++) self->bytes[idx] = func_020a9828() % 255;
    for (idx = 0; idx < 10; idx++) self->slots[idx] = -1;
    self->f100 = 0;
    if (data_0219ea8c == 0) func_02067194();
    if (f != 0) {
        flag = data_0219eaa4[0];
        if (flag == 0) func_020a9698(buf, data_021016f0, d);
        result = func_020670e0((int)(flag ? (char *)data_0219eaa4 : buf), 0x6cfc, &self->fcc, 0);
    } else result = 1;
    return result ? 0 : 3;
}


