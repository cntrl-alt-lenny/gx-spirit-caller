#include <nitro/fs.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>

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
extern void NNS_SndArcGetFileID(pair_0208904c_t *out);
extern int FS_OpenFileFast(Self *self, Pair p);
extern void NNS_SndStrmInit(struct Obj *o);
extern void func_0203856c(state_021_4set_t *p, int v);
extern void func_0203c11c(void);
typedef struct { char _pad[0x64]; unsigned int flag; } ctx_020919d8_t;
void func_0203ab90(int priority) {
    Entry *p = data_0219d2a8;
    int i;
    char *q;
    Pair pair;
    Self ctx;
    NNS_FndInitList(&data_0219cf90, 0);
    NNS_FndInitList(&data_0219cf9c, 0);
    q = data_0219d068[0];
    for (i=0; i<24; i++,q+=24) NNS_FndAppendListObject((char *)&data_0219cf9c,q);
    NNS_SndArcGetFileID(&pair);
    FS_InitFile((Obj_t *)&ctx);
    FS_OpenFileFast(&ctx,pair);
    for (i=0; i<16; i++) data_0219d8c8[i]=0;
    for (i=0; i<8; i++,p++) {
        p->fbc=i;
        p->f60=p->f64=*(int *)((char *)&ctx+0x24);
        NNS_SndStrmInit((struct Obj *)p->obj);
        p->fb0=0;
        p->f74=0; p->f78=0; p->f7c=0; p->f80=0; p->f84=0;
        p->fc1=0;
        func_0203856c(&p->f88,127);
        func_0203856c(&p->f94,127);
        func_0203856c(&p->fa0,64);
    }
    FS_CloseFile((int *)&ctx);
    data_0219cf88.a=0;
    OS_CreateThread(data_0219cfa8,func_0203c11c,0,data_0219cf88.b+0x600,0x600,priority);
    OS_WakeupThreadDirect((ctx_020919d8_t *)data_0219cfa8);
}



