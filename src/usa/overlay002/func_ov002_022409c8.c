typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
struct Request { char pad[0xd70]; int side; int first; int second; };
struct Self02240a10;
extern int data_ov002_022cd664[];
extern struct State data_ov002_022ce1a8;
extern struct Request data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern int func_ov002_02240928(struct Self02240a10 *self, int arg1, int arg2);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
/* The original caller consumes r0; the recovered callee's void return is incomplete. */
extern int func_ov002_0228c70c(int a, int b, int c, int d, int e);
int func_ov002_022409c8(struct Self *self) {
    int first, second;
    if (data_ov002_022cd664[self->side] == 1) {
        first = func_ov002_0228c70c((int)self, self->side, -1, -1, -1);
        if (first < 0) return 1;
        func_ov002_0223dbd0(self, self->side, first);
        second = func_ov002_0228c70c((int)self, self->side, -1, -1, first);
        if (second < 0) return 1;
        func_ov002_0223dbd0(self, self->side, second);
        second = func_ov002_0228c70c((int)self, 1-self->side, 1, 0, -1);
        if (second < 0) return 1;
        func_ov002_0223dbd0(self, 1-self->side, second);
        return 1;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_021ae320(self->side, 0x82);
        func_ov002_02259274(self->side, self->id, (int)func_ov002_02240928);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_021ae320(self->side, 0x83);
        func_ov002_02259274(self->side, self->id, (int)func_ov002_02240928);
        data_ov002_022ce1a8.state++;
        return 0;
    case 4:
        func_ov002_021ae320(self->side, 0x84);
        func_ov002_02259274(self->side, self->id, (int)func_ov002_02240928);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1: case 3: case 5:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.side, data_ov002_022d008c.first + data_ov002_022d008c.second);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
        }
        return 0;
    }
    return 1;
}

