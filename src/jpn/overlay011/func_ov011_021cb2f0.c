typedef struct Obj {
    void *resource;
    int f4, f8, fc;
    unsigned short f10, f12;
    unsigned short kind:4, enabled:1, flags:11;
    unsigned short rest16:14, flag16:1, top16:1;
    unsigned int x:7, y:7, z:3, rest:15;
    unsigned int a:8, b:8, hi:16;
    int f20;
    unsigned short c:8, d:8;
    unsigned short e:8, f:8;
} Obj;
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void *func_02006bf0(void *p, int a, int b);
extern void Task_Invoke(void *p);
struct View { char pad[0x268]; unsigned a268:5, kind:4, rest268:23; };
extern struct View data_ov011_021d3f5c;
extern void *data_ov011_021d37f0[];
extern void *data_ov011_021d37c8[];
extern unsigned char data_ov011_021d2ed8[];
extern unsigned char data_ov011_021d2ed9[];
void func_ov011_021cb2f0(int mode) {
    Obj cfg;
    struct View *s = &data_ov011_021d3f5c;
    func_0201d428(&cfg);
    cfg.kind = 1;
    cfg.x = 0;
    cfg.y = 0;
    cfg.a = 64;
    cfg.b = 64;
    cfg.f8 = 0;
    cfg.fc = 0;
    cfg.f10 = 0;
    cfg.enabled = 1;
    cfg.z = 3;
    switch (mode) {
    case 1: {
        cfg.resource = func_02006bf0(data_ov011_021d37f0[s->kind], 4, 0);
        cfg.c = 0;
        cfg.d = 0;
        cfg.e = data_ov011_021d2ed8[s->kind * 2];
        cfg.f = data_ov011_021d2ed9[s->kind * 2];
        cfg.flag16 = 1;
        break;
    }
    case 0:
        cfg.resource = func_02006bf0(data_ov011_021d37c8[10], 4, 0);
        break;
    }
    func_0201e564(&cfg);
    Task_Invoke(cfg.resource);
}
