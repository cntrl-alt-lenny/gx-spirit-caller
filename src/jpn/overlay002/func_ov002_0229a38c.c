typedef struct { char pad[0x30]; int step; char gap[0xb7c]; int active, timer; } Duel;
typedef struct { char pad[0xd4]; int flag, other, timer; } State;
extern Duel data_02103fcc;
extern State data_ov002_022d0e4c;
extern struct { char pad[0x3c]; int state; } data_ov002_022d1a18;
extern struct { int a, player; } data_ov002_022cd65c;
extern struct { char pad[0xd48]; int active; } data_ov002_022d008c;
extern int data_ov002_022d10dc[];
extern char data_ov002_022d1330[];
extern int func_ov002_022a1760(int *p);
extern void func_ov002_0229f678(void *self);
extern int func_ov002_021ca618(int idx);
extern void func_ov002_0225974c(void);
extern void func_ov002_022a8188(void *obj);
extern void func_ov002_021b0114(int arg0);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_ov002_021b00a4(void);
static inline long is_negative(void) { return data_ov002_022d1a18.state < 0; }
void func_ov002_0229a38c(void) {
    int step = data_02103fcc.step + 1;
    if (data_02103fcc.active == 0) return;
    if (is_negative() != 0) {
        if (func_ov002_022a1760(data_ov002_022d10dc) != 0) {
            if (data_ov002_022d0e4c.timer > 0) {
                data_ov002_022d0e4c.timer -= step;
                if (data_ov002_022d0e4c.timer <= 0) {
                    func_ov002_0229f678(data_ov002_022d10dc);
                    data_ov002_022d0e4c.flag = data_ov002_022d0e4c.flag < 1 ? 1 : data_ov002_022d0e4c.flag;
                    data_ov002_022d0e4c.timer = 0;
                }
            }
        }
        return;
    }
    if (func_ov002_021ca618(data_ov002_022cd65c.player) != 0 && data_ov002_022d0e4c.timer > 0) {
        data_ov002_022d0e4c.timer -= step;
        if (data_ov002_022d0e4c.timer <= 0) {
            if (data_ov002_022d008c.active != 0) func_ov002_0225974c();
            if (func_ov002_022a1760(data_ov002_022d10dc) != 0) func_ov002_0229f678(data_ov002_022d10dc);
            func_ov002_022a8188(data_ov002_022d1330);
            data_ov002_022d0e4c.flag = data_ov002_022d0e4c.flag < 1 ? 1 : data_ov002_022d0e4c.flag;
            func_ov002_021b0114(data_ov002_022cd65c.player);
            data_ov002_022d0e4c.timer = 0;
        }
        if (data_ov002_022d0e4c.timer < 1260 && data_ov002_022d0e4c.timer / 60 != (data_ov002_022d0e4c.timer + step) / 60)
            func_020371b8(142, -1, 0, 1);
    }
    if (data_02103fcc.timer > 1) {
        data_02103fcc.timer -= step;
        if (data_02103fcc.timer <= 1) {
            data_02103fcc.timer = 1;
            data_ov002_022d0e4c.flag = data_ov002_022d0e4c.flag < 1 ? 1 : data_ov002_022d0e4c.flag;
            func_ov002_021b00a4();
        }
    }
}











