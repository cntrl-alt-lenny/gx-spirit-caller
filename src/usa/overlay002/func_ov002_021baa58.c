struct Rec { unsigned int id : 13; unsigned int flag13 : 1; unsigned int mid : 8; unsigned int hi : 8; };

extern void func_ov002_021b21bc(struct Rec *p);
extern void func_ov002_021b26c4(int v);
extern void func_ov002_021b9174(int a0, int kind, struct Rec *p, int hi, int lo);
extern void func_ov002_021b9288(int a0, int kind, struct Rec *p, int lo);
extern void func_ov002_021ba03c(int a0, struct Rec *p);
extern void func_ov002_021ba0c0(int a0, struct Rec *p);
extern void func_ov002_021ba108(int a0, struct Rec *p);
extern void func_ov002_021c2960(struct Rec *p);
extern void func_ov002_021c29dc(struct Rec *p, int v);
extern int func_ov002_021c3674(int a0, struct Rec *p);

void func_ov002_021baa58(int arg0, int kind, int v, struct Rec *p) {
    switch (kind) {
    case 12:
        func_ov002_021ba108(arg0, p);
        break;
    case 13:
        if (v != 0)
            func_ov002_021ba0c0(arg0, p);
        else
            func_ov002_021ba03c(arg0, p);
        break;
    case 14:
        func_ov002_021c2960(p);
        break;
    case 15:
        func_ov002_021c29dc(p, v);
        break;
    case 11:
        func_ov002_021c3674(arg0, p);
        break;
    case 16:
        break;
    default:
        if (kind < 5)
            func_ov002_021b9174(arg0, kind, p, ((unsigned short)v >> 8) & 0xff, v & 0xff);
        else
            func_ov002_021b9288(arg0, kind, p, v & 0xff);
        break;
    }
    if (kind != 11 && kind != 12 && kind != 13)
        return;
    func_ov002_021b21bc(p);
    func_ov002_021b26c4(p->hi * 2 + p->flag13);
}
