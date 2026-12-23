typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 id; u16 side:1; u16 rest:15; char pad[8]; u16 mode; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct Record { unsigned card:13; unsigned bit:1; unsigned pad:8; unsigned value:8; unsigned pad2:2; };
struct State { char pad[0x5a8]; int state, slot, flag; };
struct Player { int pad, side; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022cd65c;
extern char data_ov002_022cf08c[];
extern int func_ov002_021b0b24(int self, int arg1);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021bcf50(int self);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d5c68(int, int, int, int);
extern int func_ov002_021dec64(int arg0, int arg1, int arg2, int arg3, int arg4);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0227ab74(int a, struct Record *b, int c, int d, unsigned e);
int func_ov002_02227744(struct Self *self) {
    int pair, a, b, c, d;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        switch (self->mode) {
        case 1:
        case 3:
            if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0 &&
                func_ov002_0223de48((struct Node *)self, 1, 0) != 0) {
                pair = func_ov002_0223dda4((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                pair = func_ov002_0223dda4((struct node *)self, 1);
                c = (u8)pair;
                d = ((int)(u16)pair >> 8) & 0xff;
                self->mode = 1;
                if (func_ov002_02257564((int)self, a, b) == 0) return 0;
                self->mode = 3;
                if (func_ov002_02257564((int)self, c, d) == 0) return 0;
                data_ov002_022ce1a8.flag = func_ov002_021b3dec(a, b, 0xfb6);
                data_ov002_022ce1a8.slot = func_ov002_021bcf50(self->side);
                if (data_ov002_022ce1a8.slot >= 0) {
                    func_ov002_021dec64((int)self, a, b, a, data_ov002_022ce1a8.slot);
                    func_ov002_021d5c68(self->side, (u16)((u8)a | ((u8)data_ov002_022ce1a8.slot << 8)), (u16)((u8)c | ((u8)d << 8)), 11);
                    if (self->side == data_ov002_022cd65c.side) func_ov002_021b0b24(0x30, 1);
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0) {
                pair = func_ov002_0223dda4((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                if (func_ov002_02257564((int)self, a, b) != 0) {
                    data_ov002_022ce1a8.flag = func_ov002_021b3dec(a, b, 0xfb6);
                    data_ov002_022ce1a8.slot = func_ov002_021bc5e4(self->side);
                    if (data_ov002_022ce1a8.slot >= 0 && func_ov002_021ca1d8(self->side) != 0) {
                        func_ov002_0227ab74(self->side, (struct Record *)(data_ov002_022cf08c + (a & 1) * 0x868 + 0x30 + b * 20), 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (data_ov002_022ce1a8.flag != 0) func_ov002_021d58dc(self->side, data_ov002_022ce1a8.slot, 0xfb6, 2, 0);
        return 0;
    }
    return 0;
}


