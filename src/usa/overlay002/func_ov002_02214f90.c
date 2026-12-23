typedef unsigned short u16;
struct Obj { u16 id; u16 side:1, rest:15; u16 pad:2, skip:1, rest4:13; };
struct Node { unsigned int id:13, flag:1, pad:8, sub:8, rest:2; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021bc538(int arg0);
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_0227ab74(int side, void *slot, int a, int b, unsigned int flags);
int func_ov002_02214f90(struct Obj *p) {

    if (p->skip) return 0;
    if (func_ov002_021ca1d8(p->side) == 0) return 0;
    if (func_ov002_021ca310(p->side, 0x14f8) == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f: {
        if (func_ov002_021bc538(p->side) == 0) return 0x7e;
        struct Node node = {0};
        node.id = 0x14f8;
        node.flag = p->side;
        func_ov002_0227ab74(p->side, &node, 1, 1, 1);
        return 0x7f;
    }
    case 0x7e:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}


