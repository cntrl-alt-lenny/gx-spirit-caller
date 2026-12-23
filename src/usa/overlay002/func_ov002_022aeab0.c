typedef struct Obj {
    int pad0[14];
    int f38;
    int pad1;
    int f40;
} Obj;

typedef struct Data {
    char pad[0xd4];
    int f_d4;
} Data;

extern Data data_ov002_022d0e4c;
extern int func_ov002_022ae148(int a);
extern void func_ov002_0225974c(void);
extern void func_ov002_022ae884(Obj *o, int b);

void func_ov002_022aeab0(Obj *obj) {
    int v;
    if (func_ov002_022ae148(1) == 0) {
        return;
    }
    func_ov002_0225974c();
    func_ov002_022ae884(obj, 0);
    v = data_ov002_022d0e4c.f_d4;
    if (v < 8) {
        v = 8;
    }
    data_ov002_022d0e4c.f_d4 = v;
    obj->f38 = 4;
    obj->f40 = 1;
}
