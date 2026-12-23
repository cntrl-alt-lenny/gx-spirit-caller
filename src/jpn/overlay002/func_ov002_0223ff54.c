#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 pad4:6; u16 field:9; u16 rest4:1; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_022576f4(void *self);
extern void func_ov002_0223dbd0(struct Self *self,int side,int slot);
extern int func_ov002_022574e0(int a0,int a1,int a2);
extern int func_ov002_02280b30(int side,int other,int previous,int a,int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_02259274(int arg0,int arg1,int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_0223fc8c(void *arg0,int arg1,int arg2);
int func_ov002_0223ff54(struct Self *self) {
    switch(data_ov002_022ce1a8.step) {
    case 0:
        if(func_ov002_022576f4(self)==0) return 1;
        if(data_ov002_022cd664[self->side]==1) {
            int count=0;
            int previous=-1;
            if(data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.index * 2 + data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.player == self->field) {
                func_ov002_0223dbd0(self,self->side,self->slot);
                count++;
            }
            for(;count<2;count++) {
                previous=func_ov002_02280b30(self->side,1-self->side,previous,1,1);
                if(previous>-1 && func_ov002_022574e0((int)self,1-self->side,previous)!=0)
                    func_ov002_0223dbd0(self,1-self->side,previous);
            }
            return 1;
        }
        func_ov002_021ae3a4(0x73);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if(data_ov002_022cf08c.dialogResult==0) return 1;
        func_ov002_02259274(self->side,self->id,(int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        if(func_ov002_0225930c()) {
            func_ov002_0223dbd0(self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
            if(func_ov002_022576f4(self)==1) return 1;
            data_ov002_022ce1a8.step++;
            return 0;
        }
        data_ov002_022ce1a8.step-=2;
        return 0;
    case 3:
        func_ov002_021ae3a4(0x75);
        data_ov002_022ce1a8.step++;
        return 0;
    case 4:
        if(data_ov002_022cf08c.dialogResult==0) return 1;
        func_ov002_02259274(self->side,self->id,(int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.step++;
        return 0;
    case 5:
        if(func_ov002_0225930c()) {
            func_ov002_0223dbd0(self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.step-=2;
        return 0;
    }
    return 0;
}
