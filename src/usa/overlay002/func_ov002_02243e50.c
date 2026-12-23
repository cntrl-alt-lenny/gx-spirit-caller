typedef unsigned short u16;
struct S0223dad0 { u16 id; u16 side:1; u16 rest:15; char pad[2]; u16 lo:8; u16 hi:8; u16 arr[1]; };
struct GState { char pad[0x5b8]; int state; };
struct GValue { char pad[0xb0]; u16 a; u16 b; };
extern struct GState data_ov002_022ce1a8;
extern struct GValue data_ov002_022d0d8c;
extern void func_ov002_0223d9e0(struct S0223dad0 *self, unsigned short val);
extern void func_ov002_0226afc0(int arg0, int arg1, int arg2);
extern void func_ov002_0226b000(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_0226b068(int arg0, int arg1);
int func_ov002_02243e50(struct S0223dad0 *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_0226b000(self->side, self->id, 1, 0xff);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        func_ov002_0223d9e0(self, data_ov002_022d0d8c.b);
        func_ov002_0226afc0(1 - self->side, 0x171f, data_ov002_022d0d8c.b);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_0226b068(self->side, self->id);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        func_ov002_0223d9e0(self, data_ov002_022d0d8c.a);
        func_ov002_0226afc0(1 - self->side, 0x1357, data_ov002_022d0d8c.a);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}

