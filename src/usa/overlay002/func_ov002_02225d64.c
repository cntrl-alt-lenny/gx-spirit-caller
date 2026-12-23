typedef unsigned short u16;
struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct Card { unsigned int id:13; unsigned int rest:19; };
struct Side { int value; char pad[0x25c]; struct Card card; char tail[0x604]; };
struct Slot { int value; char pad[0x864]; };
extern struct Side data_ov002_022cf08c[];
extern struct Slot data_ov002_022cf09c[];
extern int data_ov002_022cd664[];
extern struct { char pad[0x5a8]; int state; int step; } data_ov002_022ce1a8;
extern struct { char pad[0xd44]; int choice; } data_ov002_022d008c;
extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ae434(int a, int b, int c, int d, int e, int f);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void func_ov002_021d86ec(int arg0);
extern void func_ov002_021df64c(int arg0, int arg1);
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_02225d64(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf09c[self->bit & 1].value == 0) return 0;
        if (data_ov002_022cd664[self->bit] == 1)
            data_ov002_022d008c.choice = 0;
        else
            func_ov002_021ae434(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.step = data_ov002_022d008c.choice;
        func_ov002_0226afe0(1-self->bit, self->id, data_ov002_022d008c.choice);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c97ac(self->bit, 13, 0) == 0) {
            func_ov002_021e2728(self->bit);
            func_ov002_021d86ec(self->bit);
            func_ov002_021e2728(self->bit);
        }
        return 0x7d;
    case 0x7d: {
        int id = data_ov002_022cf08c[self->bit & 1].card.id;
        switch (data_ov002_022ce1a8.step) {
        case 0: if (!func_0202e1e0(id)) return 0x64; break;
        case 1: if (func_0202b824(id) != 0x16) return 0x64; break;
        case 2: if (func_0202b824(id) != 0x17) return 0x64; break;
        }
        func_ov002_021df64c(self->bit, data_ov002_022cf08c[(1-self->bit)&1].value);
        func_ov002_021df64c(1-self->bit, data_ov002_022cf08c[self->bit&1].value);
        return 0x64;
    }
    case 0x64:
        func_ov002_021e277c(self->bit);
        return 0;
    }
    return 0;
}
