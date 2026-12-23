typedef unsigned short u16;
typedef unsigned char u8;
struct Arg {
    u16 id;
    u16 side:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
    u16 pad:6; u16 number:9; u16 top:1;
};
struct Node;
struct node;
struct Card { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned value:8; unsigned rest:2; char tail[16]; };
struct Player { char pad[48]; struct Card cards[5]; char tail[2004]; };
struct Count { u16 value; char pad[18]; };
struct Counts { struct Count slots[5]; char tail[2052]; };
extern struct Player data_ov002_022cf08c[];
extern struct Counts data_ov002_022cf0c2[];
extern struct Counts data_ov002_022cf0c4[];
extern int func_0202e2a4(int unused0);
extern int func_ov002_021c1008(int side, int index, int mode);
extern int func_ov002_021de588(struct Arg *arg, int side, int index, int flags);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);

int func_ov002_02236e28(struct Arg *self) {
    int side, slot;
    int number, a, b;
    int pair, off;
    if (self->mode == 3) {
        if (self->number != data_ov002_022cf08c[self->side & 1].cards[self->slot].value * 2 +
                            data_ov002_022cf08c[self->side & 1].cards[self->slot].flag) return 0;
        if (data_ov002_022cf0c4[self->side & 1].slots[self->slot].value == 0) return 0;
        if (data_ov002_022cf0c2[self->side & 1].slots[self->slot].value != 0) return 0;
        if (func_ov002_0223de48((struct Node *)self, 0, 0)) {
            pair = func_ov002_0223dda4((struct node *)self, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (func_ov002_02257564((int)self, side, slot)) {
                off = (side & 1) * 0x868;
                number = ((struct Player *)((char *)data_ov002_022cf08c + off))->cards[slot].value * 2 +
                         ((struct Player *)((char *)data_ov002_022cf08c + off))->cards[slot].flag;
                if (!func_ov002_021de588(self, side, slot, 0x2000)) return 0;
                if (!func_0202e2a4(((struct Player *)((char *)data_ov002_022cf08c + off))->cards[slot].id)) {
                    a = ((struct Counts *)((char *)data_ov002_022cf0c2 + off))->slots[slot].value;
                    b = ((struct Counts *)((char *)data_ov002_022cf0c4 + off))->slots[slot].value;
                    func_ov002_021e267c(self->side, self->id, 0x41,
                        (u16)((number << 3) + (func_ov002_021c1008(side, slot, 1) << 2) + (a << 1) + b));
                    func_ov002_021e267c(self->side, self->id, 2, 0);
                }
            }
        }
        return 0;
    }
    return 0;
}
