#include "../game/ov002_duel.h"

struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 pad[2]; u16 f8; u16 fA; };
struct State { char pad[0x5a8]; int state; int slot; int flag; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int func_ov002_02257564(int, int, int);
extern u16 func_ov002_021b38e4(int, int, int);
extern int func_ov002_021ff2cc(S021ff3bc *, int);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_FindFreeMonsterZone(int);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueCommand(u16, u16, u16, u16);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveCombinationAttack(struct Self *self, int arg) {
    int pair = Ov002_GetTargetSlot((struct node *)self, 0);
    int side = (u8)pair;
    int index = ((int)(u16)pair >> 8) & 0xff;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) == 0) return 0;
        self->fA = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        if (func_ov002_02257564((int)self, side, index) != 0) {
            pair = func_ov002_021b38e4(side, index, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (func_ov002_021ff2cc((S021ff3bc *)self, arg) != 0) {
                data_ov002_022ce1a8.flag = Ov002_SlotHasEffect(side, index, 0xfb6);
                data_ov002_022ce1a8.slot = Ov002_FindFreeMonsterZone(self->bit0);
                func_ov002_0227acc8(side, &data_ov002_022cf08c.players[side & 1].slots[index], 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (data_ov002_022ce1a8.flag != 0)
            Ov002_QueueAddSlotEffect(self->bit0, data_ov002_022ce1a8.slot, 0xfb6, 2, 0);
        return 0x7f;
    case 0x7d:
        if (data_ov002_022cf08c.players[side & 1].slots[index].card.id != 0)
            Ov002_QueueCommand((u16)((side ? 0x8000 : 0) | 0x1b), (u16)index, 0, 0);
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}
