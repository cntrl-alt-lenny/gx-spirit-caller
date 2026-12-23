typedef struct { int f_0, f_4; unsigned short h_8, h_a; } state_4cl_t;
typedef struct { int field_0, field_4, field_8, field_c, field_10; char pad14[4]; int field_18, field_1c; } Obj_t;
typedef struct { unsigned short f0, f2, f4, pad6; int f8, fc, f10; } Ctl;
typedef struct { int f0, f4, f8; } Entry;
typedef struct { int f0, f4, f8, fc, f10; char pad14[0x44]; unsigned char f58; char pad59[3]; } Rec;
extern Ctl data_0219c3a0;
extern state_4cl_t data_0219c3b4;
extern Entry data_0219c3c0[];
extern Rec data_0219c408[];
extern void func_0207d0d0(state_4cl_t *p, unsigned short v);
extern void func_02098294(Obj_t *obj);
extern int func_02097f44(void *p, void *arg);
extern int func_02097efc(int *self);
extern void func_02094500(void *dst, int val, int size);
int func_02039790(void *arg, int mode) {
    int buf[18];
    Entry *entry = data_0219c3c0;
    Rec *rec = data_0219c408;
    int i;
    func_0207d0d0(&data_0219c3b4, 0);
    data_0219c3a0.f10 = 0;
    data_0219c3a0.fc = 0;
    data_0219c3a0.f0 = 0;
    data_0219c3a0.f2 = 0;
    data_0219c3a0.f0 = 0;
    if (arg == 0 && mode == 0) {
        data_0219c3a0.f4 = 1;
        for (i = 0; i < 6; i++, entry++) {
            entry->f0 = 0;
            entry->f4 = 0;
        }
        data_0219c3a0.f8 = 0;
    } else {
        data_0219c3a0.f4 = 0;
        if (arg != 0) {
            func_02098294((Obj_t *)buf);
            func_02097f44(buf, arg);
            for (i = 6; i > 0; i--, entry++) {
                entry->f0 = buf[9];
                entry->f4 = 0;
            }
            data_0219c3a0.f8 = buf[9];
            func_02097efc(buf);
        }
    }
    for (i = 0; i < 32; i++, rec++) {
        func_02094500(rec, 0, 0x5c);
        rec->f4 = 0;
        rec->f58 = 0;
        rec->f0 = 0;
        rec->f10 = 0;
        rec->fc = 0;
    }
    return 1;
}
