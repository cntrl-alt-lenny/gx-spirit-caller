#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest:10; u16 pad4:6; u16 field:9; u16 rest4:1; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern int func_ov002_022577dc(void *self);
extern void func_ov002_0223dcc0(struct Self *self,int side,int slot);
extern int func_ov002_022575c8(int a0,int a1,int a2);
extern int func_ov002_02280c40(int side,int other,int previous,int a,int b);
extern int func_ov002_021ae484(int x);
extern void func_ov002_0225935c(int arg0,int arg1,int arg2);
extern int func_ov002_022593f4(void);
extern int func_ov002_0223fd74(void *arg0,int arg1,int arg2);
int func_ov002_0224003c(struct Self *self) {
    switch(data_ov002_022ce288.step) {
    case 0:
        if(func_ov002_022577dc(self)==0) return 1;
        if(data_ov002_022cd744[self->side]==1) {
            int count=0;
            int previous=-1;
            if(data_ov002_022cf16c.players[self->side & 1].slots[self->slot].card.index * 2 + data_ov002_022cf16c.players[self->side & 1].slots[self->slot].card.player == self->field) {
                func_ov002_0223dcc0(self,self->side,self->slot);
                count++;
            }
            for(;count<2;count++) {
                previous=func_ov002_02280c40(self->side,1-self->side,previous,1,1);
                if(previous>-1 && func_ov002_022575c8((int)self,1-self->side,previous)!=0)
                    func_ov002_0223dcc0(self,1-self->side,previous);
            }
            return 1;
        }
        func_ov002_021ae484(0x73);
        data_ov002_022ce288.step++;
        return 0;
    case 1:
        if(data_ov002_022cf16c.dialogResult==0) return 1;
        func_ov002_0225935c(self->side,self->id,(int)func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 2:
        if(func_ov002_022593f4()) {
            func_ov002_0223dcc0(self,data_ov002_022cf16c.selectedPlayer,data_ov002_022cf16c.selectedArea+data_ov002_022cf16c.selectedIndex);
            if(func_ov002_022577dc(self)==1) return 1;
            data_ov002_022ce288.step++;
            return 0;
        }
        data_ov002_022ce288.step-=2;
        return 0;
    case 3:
        func_ov002_021ae484(0x75);
        data_ov002_022ce288.step++;
        return 0;
    case 4:
        if(data_ov002_022cf16c.dialogResult==0) return 1;
        func_ov002_0225935c(self->side,self->id,(int)func_ov002_0223fd74);
        data_ov002_022ce288.step++;
        return 0;
    case 5:
        if(func_ov002_022593f4()) {
            func_ov002_0223dcc0(self,data_ov002_022cf16c.selectedPlayer,data_ov002_022cf16c.selectedArea+data_ov002_022cf16c.selectedIndex);
            return 1;
        }
        data_ov002_022ce288.step-=2;
        return 0;
    }
    return 0;
}
