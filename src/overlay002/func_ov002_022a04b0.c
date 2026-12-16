typedef unsigned short u16;
typedef struct {
    void *task;
    int f4;
    int *f8;
    int fc;
    short f10;
    u16 g12;
    u16 f14;
    u16 g16;
    unsigned f18;
    unsigned int a:8, b:8;
    char pad[8];
} Obj;
typedef struct { char pad[4]; int kind; char pad2[0x2c]; int f34; char pad3[0x5c]; int buf0[16], buf1[16], buf2[16]; } Self;
extern char data_ov002_022cbc38[], data_ov002_022cbc54[], data_ov002_022cbc70[], data_ov002_022cbc88[];
extern void *func_02006c0c(void *buf, int a, int b);
extern int func_0201d47c(Obj *);
extern int func_0201e5b8(Obj *);
extern void Task_Invoke(void *p);
extern int func_0208df94(void);
extern void func_02094550(int *src, int *dst, unsigned int count);

void func_ov002_022a04b0(Self *o, int n) {
    Obj d;
    int flag = 0;
    int w;
    int k = 0xdc40;
    char *name;
    func_0201d47c(&d);
    switch (o->kind) {
    case 0x20:
        w = 2;
        o->f34 = 2;
        name = data_ov002_022cbc38;
        break;
    case 0xb:
        o->f34 = 0x16;
        name = data_ov002_022cbc54;
        w = 7;
        flag = 1;
        break;
    default:
        if (o->kind < 0) {
            o->f34 = 0x15;
            name = data_ov002_022cbc70;
            w = 6;
            k = 0x1040;
            flag = 1;
        } else {
            name = data_ov002_022cbc88;
            w = 3;
        }
    }
    d.task = func_02006c0c(name, 4, 0);
    d.f14 = (d.f14 & ~0xf) | 8;
    d.f8 = flag ? 0 : o->buf0;
    d.fc = k;
    d.f18 = (d.f18 & ~0x1c000) | 0x1c000;
    d.f10 = w << 9;
    d.f14 |= 0x10;
    func_0201e5b8(&d);
    Task_Invoke(d.task);
    if (flag) return;
    if (o->kind == 0x20) {
        func_02094550(o->buf0, (int *)func_0208df94(), 0x80);
        return;
    }
    {
        int m;
        int i;
        int dest;
        o->f34 = n;
        func_02094550(o->buf0, (int *)func_0208df94(), 0x40);
        m = n - 2;
        i = 0;
        for (; i < m; i++) {
            dest = func_0208df94() + ((i + 1) << 6);
            func_02094550(o->buf1, (int *)dest, 0x40);
        }
        dest = func_0208df94() + ((i + 1) << 6);
        func_02094550(o->buf2, (int *)dest, 0x40);
    }
}
