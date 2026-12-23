#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4; char gap[8]; u16 result; } Card;
struct Self;
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char gap[0x18]; int slot; };
extern struct State data_ov002_022ce1a8;
extern struct Context data_ov002_022cd314;
extern int data_ov002_022cd664[];

extern int func_ov002_022576f4(void *self);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021ae434(int,int,int,int,int,int);
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_0223dbd0(struct Self *self,int side,int slot);
extern int func_ov002_02280ce4(Card *,int,int,int);
extern int func_ov002_022574e0(int a0,int a1,int a2);
extern void func_ov002_02259274(int arg0,int arg1,int arg2);
extern int func_ov002_0225930c(void);
int func_ov002_0224027c(Card *self) {
    int available, other, side, slot;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        available = func_ov002_022576f4(self) > 0;
        other = 0;
        if ((u16)(self->kind + 0xffee) <= 1) {
            side = data_ov002_022cd314.side;
            slot = data_ov002_022cd314.slot;
            if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id != 0 &&
                data_ov002_022cf08c.players[side & 1].slots[slot].value == 0 &&
                func_ov002_021c1e10(self, side, slot) != 0) {
                if (self->side != side) other = 1;
            }
        }
        if (available && other) {
            if (data_ov002_022cd664[self->side] == 1) data_ov002_022cf08c.dialogResult = 2;
            else func_ov002_021ae434(0x103, 0x1a0, 0x1a1, 0x1a2, 0, 0xf);
        } else if (other) data_ov002_022cf08c.dialogResult = 0;
        else if (available) data_ov002_022cf08c.dialogResult = 1;
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        self->result = data_ov002_022cf08c.dialogResult + 1;
        if (data_ov002_022cf08c.dialogResult != 1)
            func_ov002_0223dbd0((struct Self *)self, data_ov002_022cd314.side, data_ov002_022cd314.slot);
        if (data_ov002_022cf08c.dialogResult == 0) return 1;
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (data_ov002_022cd664[self->side] == 1) {
            slot = func_ov002_02280ce4(self,self->side,-1,1);
            func_ov002_0223dbd0((struct Self *)self,self->side,slot);
            return 1;
        }
        func_ov002_021ae320(self->side,0x79);
        func_ov002_02259274(self->side,self->id,(int)func_ov002_022574e0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0((struct Self *)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    }
    return 0;
}
