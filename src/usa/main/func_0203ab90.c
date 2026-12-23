typedef struct { int f_0, f_4; unsigned short h_8, h_a; } state_4cl_t;
typedef struct { int f_0, f_4; unsigned short f_8, f_a; } state_021_4set_t;
typedef struct { int a, b; } Pair;
typedef Pair pair_0208904c_t;
typedef struct { int field_0, field_4, field_8, field_c, field_10; char pad14[4]; int field_18, field_1c; } Obj_t;
typedef struct { char pad0[8]; int ctx; unsigned int flags; char pad1[0x20]; Pair rec; char tail[0x10]; } Self;
struct Obj;
typedef struct {
    int f0;
    char obj[0x5c];
    int f60, f64;
    char pad68[0xc];
    int f74, f78, f7c, f80, f84;
    state_021_4set_t f88, f94, fa0;
    char padac[4];
    unsigned short fb0;
    char padb2[0xa];
    unsigned char fbc;
    char padbd[4];
    unsigned char fc1;
    char padc2[2];
} Entry;
extern state_4cl_t data_0219cf90, data_0219cf9c;
extern char data_0219d068[24][24];
extern Entry data_0219d2a8[8];
extern unsigned char data_0219d8c8[16];
extern struct { int a; char *b; } data_0219cf88;
extern char data_0219cfa8[];
extern void func_0207d0d0(state_4cl_t *p, unsigned short v);
extern void func_0207d044(char *r0, char *r1);
extern void func_02088f64(pair_0208904c_t *out);
extern void func_02098294(Obj_t *obj);
extern int func_02097f94(Self *self, Pair p);
extern void func_020884b8(struct Obj *o);
extern void func_0203856c(state_021_4set_t *p, int v);
extern int func_02097efc(int *self);
extern void func_0203c11c(void);
extern void func_02091c3c(char *ctx, void (*entry)(void), int arg, char *stack, int size, int priority);
typedef struct { char _pad[0x64]; unsigned int flag; } ctx_020919d8_t;
extern void func_020918f0(ctx_020919d8_t *ctx);
void func_0203ab90(int priority) {
    Entry *p = data_0219d2a8;
    int i;
    char *q;
    Pair pair;
    Self ctx;
    func_0207d0d0(&data_0219cf90, 0);
    func_0207d0d0(&data_0219cf9c, 0);
    q = data_0219d068[0];
    for (i=0; i<24; i++,q+=24) func_0207d044((char *)&data_0219cf9c,q);
    func_02088f64(&pair);
    func_02098294((Obj_t *)&ctx);
    func_02097f94(&ctx,pair);
    for (i=0; i<16; i++) data_0219d8c8[i]=0;
    for (i=0; i<8; i++,p++) {
        p->fbc=i;
        p->f60=p->f64=*(int *)((char *)&ctx+0x24);
        func_020884b8((struct Obj *)p->obj);
        p->fb0=0;
        p->f74=0; p->f78=0; p->f7c=0; p->f80=0; p->f84=0;
        p->fc1=0;
        func_0203856c(&p->f88,127);
        func_0203856c(&p->f94,127);
        func_0203856c(&p->fa0,64);
    }
    func_02097efc((int *)&ctx);
    data_0219cf88.a=0;
    func_02091c3c(data_0219cfa8,func_0203c11c,0,data_0219cf88.b+0x600,0x600,priority);
    func_020918f0((ctx_020919d8_t *)data_0219cfa8);
}



