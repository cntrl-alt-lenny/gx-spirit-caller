typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad; u16 f6; };
struct State { char pad[0x5b8]; int state; };
struct Command { char pad[0xd44]; int flag; char pad2[0x28]; int side; int slot; int extra; };
extern struct State data_ov002_022ce1a8;
extern struct Command data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern int func_ov002_022576f4(void *self);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_022579d0(int a, int b);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
int func_ov002_022439fc(struct Self *self) {
    int limit, message, other;
    int next;
    other = 0;
    switch (self->id) {
    case 0x17e2: limit = 2; message = 0x8d; next = 0x21; break;
    case 0x17ec: limit = 3; other = 1; message = 0x73; next = 0x75; break;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (func_ov002_022576f4(self) == 0) return 1;
        if (other) {
            if (data_ov002_022cd664[self->side] == 1)
                data_ov002_022d008c.flag = 1;
            else
                func_ov002_021ae3a4(message);
        } else {
            func_ov002_021ae320(self->side, message);
            data_ov002_022d008c.flag = 1;
        }
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 4:
        if (data_ov002_022d008c.flag == 0) return 1;
        func_ov002_02259274(self->side, self->id, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
    case 5:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022d008c.side, data_ov002_022d008c.slot + data_ov002_022d008c.extra);
            if (func_ov002_02257790(self, func_ov002_0223fc8c) == 0) return 1;
            if (limit <= (int)((unsigned)self->f6 << 16 >> 24)) return 1;
            data_ov002_022ce1a8.state = 3;
            return 0;
        }
        data_ov002_022ce1a8.state -= 2;
        return 0;
    case 3:
        if (data_ov002_022cd664[self->side] == 1) {
            data_ov002_022d008c.flag = func_ov002_022579d0((int)self, 1 - self->side) > (int)((unsigned)self->f6 << 16 >> 24);
        } else {
            func_ov002_021ae3a4(next);
        }
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 0;
}


