typedef unsigned short u16;
typedef unsigned int u32;
struct Obj { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 values[4]; u16 count; };
struct Card { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 tail:2; };
struct Bank { char pad0[0x10]; u32 count; char pad1[0x24c]; struct Card cards[386]; };
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;
extern struct Bank data_ov002_022cf08c[];
extern char data_ov002_022cf09c[];
extern unsigned int func_0202b854(int id);
extern int func_0202de48(int unused0);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern int func_ov002_021ca1d8(int a);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021d86ec(int arg0);
/* Original supplies only r0-r2; thunk replaces r3. */
extern int func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
/* Original supplies no arguments to these unused parameters. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222d5dc(struct Obj *self) {
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        for (i=0; i<4; i++) {
            if (i >= data_ov002_022cf08c[self->side & 1].count) break;
            self->values[i] = data_ov002_022cf08c[self->side & 1].cards[i].value * 2 + data_ov002_022cf08c[self->side & 1].cards[i].flag;
        }
        self->count = func_ov002_021ca1d8(self->side);
        data_ov002_022ce1a8.index = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        i = data_ov002_022ce1a8.index;
        if (i == 4) return 0x64;
        if (*(int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) == 0) return 0x64;
        func_ov002_021d46ac((u16)((self->side ? 0x8000 : 0) | 0x57), 0xd, self->values[i], 0);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c97ac(self->side, 0xd, 0) == 0) func_ov002_021e2728(self->side);
        func_ov002_021d86ec(self->side);
        if (func_0202de48(data_ov002_022cf08c[self->side & 1].cards[0].id) == 0 && (int)func_0202b854(data_ov002_022cf08c[self->side & 1].cards[0].id) <= 3) {
            if (self->count != 0 && func_ov002_021bc538(self->side) != 0) {
                func_ov002_0227acc8(self->side, &data_ov002_022cf08c[self->side & 1].cards[0], 1, self->id << 16);
            } else {
                func_ov002_021e1304(self->side, 1, 0);
            }
        } else {
            if (func_ov002_021c97ac(self->side, 0xd, 0) == 0) func_ov002_021e2728(self->side);
        }
        data_ov002_022ce1a8.index++;
        return 0x7f;
    case 0x64:
        func_ov002_021e2b6c();
        func_ov002_021e277c(self->side);
        return 0;
    default: return 0;
    }
}
