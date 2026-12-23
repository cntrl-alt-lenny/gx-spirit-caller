typedef unsigned short u16;
struct Obj { u16 id; u16 pad[3]; u16 values[2]; };
struct State { char pad[0x5a8]; int state; int count; };
struct Player { char pad[0xcec]; int side; };
struct Result { char pad[0xb2]; u16 value; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022d008c;
extern struct Result data_ov002_022d0d8c;
extern int func_ov002_021b9a84(int unused0);
/* Original caller supplies only r0 and r1 to the four-argument thunk. */
extern int func_ov002_021d8198();
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0226b0a4(int arg0, int arg1, int arg2);
int func_ov002_0222d374(struct Obj *self) {
    int state = data_ov002_022ce1a8.state;
    int side = data_ov002_022d008c.side ^ data_ov002_022ce1a8.count;
    switch (state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        self->values[0] = 0;
        self->values[1] = 0;
        return 0x7f;
    case 0x7f:
        if (func_ov002_022535a4(side, self->id, 0) == 0) return 0x79;
        func_ov002_0226b0a4(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->values[side] = data_ov002_022d0d8c.value;
        return 0x78;
    case 0x79:
        func_ov002_0226af64(1 - side);
        return 0x78;
    case 0x78:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        data_ov002_022ce1a8.count = 0;
        return 0x77;
    case 0x77:
        if (self->values[side] != 0) {
            func_ov002_021d8198(side, func_ov002_021b9a84(self->values[side]));
        }
        return ++data_ov002_022ce1a8.count < 2 ? 0x77 : 0x6e;
    case 0x6e:
        func_ov002_021e277c(data_ov002_022d008c.side);
        func_ov002_021e277c(1 - data_ov002_022d008c.side);
        return 0;
    default:
        return 0;
    }
}

