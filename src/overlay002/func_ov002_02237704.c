typedef unsigned short u16;
typedef unsigned char u8;
struct node;
struct Node;
struct Ov002Self;
struct Card { u16 id; u16 side:1; u16 kind:5; u16 rest0:10; u16 pad:2; u16 flag:1; u16 rest:13; };
struct Row { u16 value; char pad[18]; };
struct Side { struct Row rows[11]; char pad[1932]; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce288;
extern struct Side data_ov002_022cf1a4[];
extern struct Side data_ov002_022cf1a2[];
extern int func_ov002_021d6808(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
/* The 0x7f path forwards incoming r1, unused by the one-argument C callee. */
extern int func_ov002_0220e77c(struct Card *self, int unused);
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_0223df38(struct Node *self, int idx, int *out);
int func_ov002_02237704(struct Card *self, int arg1) {
    int pair, side, kind;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (!self->flag && func_ov002_0223df38((struct Node *)self, 0, 0)) {
            pair = func_ov002_0223de94((struct node *)self, 0);
            side = (u8)pair;
            kind = (u8)((u16)pair >> 8);
            if (data_ov002_022cf1a4[side & 1].rows[kind].value != 0 &&
                data_ov002_022cf1a2[side & 1].rows[kind].value == 0)
                func_ov002_021d6808((struct Ov002Self *)self, side, kind, 0, 1);
        }
        return 0x7f;
    case 0x7f:
        return func_ov002_0220e77c(self, arg1);
    default:
        return 0;
    }
}
