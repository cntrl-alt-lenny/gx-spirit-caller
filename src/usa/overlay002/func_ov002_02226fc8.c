typedef unsigned short u16;
typedef unsigned char u8;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 pad[2]; u16 f8; u16 fA; };
struct State { char pad[0x5a8]; int state; int slot; int flag; };
struct Row { unsigned id:13; unsigned rest:19; char tail[16]; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern int func_ov002_02257564(int, int, int);
extern u16 func_ov002_021b38e4(int, int, int);
extern int func_ov002_021ff2cc(S021ff3bc *, int);
extern int func_ov002_021b3dec(int, int, int);
extern int func_ov002_021bc5e4(int);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d46ac(u16, u16, u16, u16);
extern void func_ov002_021e2a4c(int);
/* The original leaves r0 unspecified at this no-input countdown call. */
extern void func_ov002_021e2b6c();
int func_ov002_02226fc8(struct Self *self, int arg) {
    int pair = func_ov002_0223dda4((struct node *)self, 0);
    int side = (u8)pair;
    int index = ((int)(u16)pair >> 8) & 0xff;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_0223de48((struct Node *)self, 0, 0) == 0) return 0;
        self->fA = 0;
        func_ov002_021e2a4c(0);
        return 0x7f;
    case 0x7f:
        if (func_ov002_02257564((int)self, side, index) != 0) {
            pair = func_ov002_021b38e4(side, index, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (func_ov002_021ff2cc((S021ff3bc *)self, arg) != 0) {
                data_ov002_022ce1a8.flag = func_ov002_021b3dec(side, index, 0xfb6);
                data_ov002_022ce1a8.slot = func_ov002_021bc5e4(self->bit0);
                func_ov002_0227acc8(side, data_ov002_022cf08c + (side & 1) * 0x868 + 0x30 + index * 20, 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (data_ov002_022ce1a8.flag != 0)
            func_ov002_021d58dc(self->bit0, data_ov002_022ce1a8.slot, 0xfb6, 2, 0);
        return 0x7f;
    case 0x7d:
        if (((struct Row *)(data_ov002_022cf08c + (side & 1) * 0x868 + index * 20 + 0x30))->id != 0)
            func_ov002_021d46ac((u16)((side ? 0x8000 : 0) | 0x1b), (u16)index, 0, 0);
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}


