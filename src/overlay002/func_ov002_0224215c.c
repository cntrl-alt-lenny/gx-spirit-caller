typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct F02203330_Self;
struct S022420ec;
struct State { char pad[0x5b8]; int step; };
struct Command { char pad[0xd70]; int side, slot, extra; };
extern struct State data_ov002_022ce288;
extern struct Command data_ov002_022d016c;
extern int data_ov002_022cd744[];
/* This caller forwards the incoming r1, unused by the recovered callee. */
extern int func_ov002_02203330(struct F02203330_Self *self, void *other);
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_0223dcc0(struct Self *self, int side, int slot);
extern int func_ov002_022575c8(int a0, int a1, int a2);
extern void func_ov002_0225935c(int arg0, int arg1, int arg2);
extern int func_ov002_022593f4(void);
/* This caller consumes r0, unlike the existing void definition. */
extern int func_ov002_0228c81c(int a, int b, int c, int d, int e);
extern int func_ov002_022420ec(struct S022420ec *self, int arg1);
int func_ov002_0224215c(struct Self *self, void *other) {
    int first, second;
    int slot;
    switch (self->id) {
    case 0x1430: first = 0x94; second = 0x95; break;
    case 0x14b0: first = 0x64; second = 0x7c; break;
    case 0x1668: first = 0x64; second = 0x7c; break;
    }
    switch (data_ov002_022ce288.step) {
    case 0:
        if (func_ov002_02203330((struct F02203330_Self *)self, other) == 0) return 1;
        if (data_ov002_022cd744[self->side] == 1) {
            slot = func_ov002_0228c81c((int)self, 1-self->side, 1, 1, -1);
            if (slot < 0) {
                for (slot=0; slot<=4; slot++) {
                    if (func_ov002_022575c8((int)self, 1-self->side, slot) != 0) break;
                }
            }
            func_ov002_0223dcc0(self, 1-self->side, slot);
            slot = func_ov002_0228c81c((int)self, self->side, -1, -1, -1);
            if (slot < 0) {
                for (slot=0; slot<=4; slot++) {
                    if (func_ov002_022575c8((int)self, self->side, slot) != 0) break;
                }
            }
            func_ov002_0223dcc0(self, self->side, slot);
            return 1;
        }
        func_ov002_021ae400(self->side, first);
        func_ov002_0225935c(self->side, self->id, (int)func_ov002_022420ec);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        func_ov002_021ae400(self->side, second);
        func_ov002_0225935c(self->side, self->id, (int)func_ov002_022420ec);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
    case 3:
        if (func_ov002_022593f4() != 0) {
            func_ov002_0223dcc0(self, data_ov002_022d016c.side, data_ov002_022d016c.slot + data_ov002_022d016c.extra);
            data_ov002_022ce288.step++;
            return 0;
        }
        data_ov002_022ce288.step--;
        return 0;
    default: return 1;
    }
}
