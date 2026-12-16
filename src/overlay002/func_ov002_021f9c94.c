typedef unsigned short u16;
struct Obj { u16 id; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5b4]; int step; };
struct Result { char pad[0xd70]; int player; int base; int idx; };
extern struct State data_ov002_022ce288;
extern struct Result data_ov002_022d016c;
extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_021deb84(int arg0, int arg1);
extern int func_ov002_022575c8(int a0, int a1, int a2);
extern int func_ov002_022593a8(int a, int b, int c);
extern int func_ov002_022593f4(void);
int func_ov002_021f9c94(struct Obj *self) {
    switch (data_ov002_022ce288.step) {
    case 0:
        func_ov002_021ae400(self->side, 0x12);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        func_ov002_022593a8(self->side, 1, (int)func_ov002_022575c8);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        if (func_ov002_022593f4()) {
            int player = data_ov002_022d016c.player;
            int slot = data_ov002_022d016c.base + data_ov002_022d016c.idx;
            int target = slot + (player << 4);
            int source = self->slot + (self->side << 4);
            unsigned mask = 1u << target;
            mask |= 1u << source;
            func_ov002_021deb84(self->side, mask);
            data_ov002_022ce288.step++;
            return 0;
        }
        data_ov002_022ce288.step--;
        return 0;
    default: return 1;
    }
}
