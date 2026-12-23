typedef struct { int f_0, f_4; unsigned short f_8, f_a; } state_021_4set_t;
typedef struct { int f_0; int f_4; int f_8, f_c; } state_021_4clear_t;
typedef struct { state_021_4set_t state; short f_c; short pad; } Entry;
typedef struct { char pad0[4]; int f4; char pad8[0x2c]; int f34; char pad38[0x32]; signed char f6a; char pad6b[2]; signed char f6d, f6e, f6f; char pad70[8]; } Item;
typedef struct { char pad0[4]; short f4, f6, f8; char pada[0x3e]; int f48; char pad4c[8]; int f54; } Global;
extern Global data_0219b200;
extern int data_0219b264[4];
extern Entry data_0219b2f0[3];
extern Item data_0219b680[28];
extern state_021_4clear_t data_0219b2a4, data_0219b28c, data_0219b274, data_0219b2bc;
extern short data_020fe3a0;
extern void func_0203856c(state_021_4set_t *p, int v);
extern void func_0203875c(void);
extern void func_020388a0(int arg);
extern void func_02087de0(int *p);
extern void func_0209275c(state_021_4clear_t *p);
void func_02034be4(void) {
    int i;
    Entry *p;
    Item *q;
    data_0219b200.f8 = 0;
    data_0219b200.f48 = 0;
    data_0219b200.f4 = -1;
    for (i=0; i<4; i++) data_0219b264[i]=0;
    p=data_0219b2f0;
    for (i=0; i<3; i++,p++) {
        func_0203856c(&p->state,127);
        data_0219b2f0[i].f_c=127;
    }
    q=data_0219b680;
    for (i=0; i<28; i++,q++) {
        q->f34=0;
        q->f6a=q->f6d=q->f6e=-1;
        q->f6f=-1;
        func_02087de0(&q->f4);
        q->f4=0;
    }
    func_0203875c();
    func_0209275c(&data_0219b2a4);
    func_0209275c(&data_0219b28c);
    func_0209275c(&data_0219b274);
    func_0209275c(&data_0219b2bc);
    data_0219b200.f6=0;
    data_0219b200.f54=0;
    data_020fe3a0=-1;
    func_020388a0(0x55555555);
}
