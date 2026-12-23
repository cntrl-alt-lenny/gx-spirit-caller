typedef unsigned short u16;
struct Obj {
    u16 id;
    u16 side:1, rest:15;
    u16 pad:2, skip:1, rest4:13;
};
struct Node { unsigned int id:13, flag:1, pad:8, sub:8, rest:2; };
struct State { char pad[0x5a8]; int state; };
struct Side { char pad[0xcec]; int side; };
struct Count { int count; char pad[0x864]; };
struct Index { char pad[0xb0]; u16 index; };
extern struct State data_ov002_022ce1a8;
extern struct Side data_ov002_022d008c;
extern struct Count data_ov002_022cf098[];
extern struct Index data_ov002_022d0d8c;
extern void *func_ov002_021c9310(int player, int kind, int extra);
extern void func_ov002_021d7a54(int player, void *node, int flag);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern void func_ov002_0226ae88(int arg0, int arg1);
int func_ov002_022150d0(struct Obj *p) {
    struct Node *node;
    unsigned char kind;
    if (p->skip) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf098[(1 - p->side) & 1].count == 0) return 0;
        func_ov002_0226ae88(1 - p->side, 0);
        return 0x7f;
    case 0x7f:
        node = func_ov002_021c9310(1 - p->side, 11, data_ov002_022d0d8c.index);
        kind = (data_ov002_022d008c.side == p->side) + 6;
        func_ov002_021e267c((1 - p->side), p->id, (u16)((kind << 4) | 1), (u16)(node->sub * 2 + node->flag));
        func_ov002_021d7a54(1 - p->side, node, 0x81);
        return 0;
    }
    return 0;
}
