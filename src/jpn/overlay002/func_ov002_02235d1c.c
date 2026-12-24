#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 kind:6; u16 rest:4; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; u16 f6,f8,fa,choice; };
typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct State { char pad[0x5a8]; int phase,count,mask; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_CountInGrave(int player,int id);
extern int func_ov002_021f4170(int id,int index);
extern int func_ov002_021ae434(int kind,int a,int b,int c,int d,int mask);
extern void func_ov002_0226afe0(int arg0,int arg1,int arg2);
extern void Ov002_QueueSetSlotCounter(int flag,int arg1,int arg2);
extern int func_ov002_0222a8e0(struct Node *self);
extern int func_ov002_02210014(Self02210104 *self,int unused1);
int func_ov002_02235d1c(struct Node *self,int unused) {
    if (self->f2.kind == 6) {
        int count=Ov002_CountInGrave(self->f2.player,self->id);
        switch(data_ov002_022ce1a8.phase) {
        case 128: {
            int player=self->f2.player;
            int idx=self->f2.idx;
            int field=self->f4.field;
            Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[idx].card;
            if (field != key->index*2+key->player) return 0;
            if (data_ov002_022cf08c.players[player&1].slots[idx].active==0) return 0;
            if (count==0) return 0;
            data_ov002_022ce1a8.count=0;
            data_ov002_022ce1a8.mask=0;
            return 127;
        }
        case 127:
            if (data_ov002_022cd664[self->f2.player]==1) {
                int i;
                for(i=0;i<3;i++) {
                    if (!(data_ov002_022ce1a8.mask & (1<<i))) {
                        data_ov002_022cf08c.dialogResult=i;
                        return 126;
                    }
                }
            } else {
                int a=func_ov002_021f4170(self->id,0);
                int b=func_ov002_021f4170(self->id,1);
                int c=func_ov002_021f4170(self->id,2);
                func_ov002_021ae434(0x103,a,b,c,0,~data_ov002_022ce1a8.mask);
            }
            return 126;
        case 126:
            self->choice=data_ov002_022cf08c.dialogResult;
            func_ov002_0226afe0(1-self->f2.player,self->id,data_ov002_022cf08c.dialogResult);
            return 125;
        case 125:
            data_ov002_022ce1a8.mask |= 1<<self->choice;
            if(count>3) count=3;
            data_ov002_022ce1a8.count++;
            if(data_ov002_022ce1a8.count<count) return 127;
            Ov002_QueueSetSlotCounter(self->f2.player,self->f2.idx,data_ov002_022ce1a8.mask);
            return 0;
        }
    } else if (self->f2.kind==15) {
        return func_ov002_0222a8e0(self);
    } else if (self->f2.kind==22) {
        return func_ov002_02210014((Self02210104 *)self,unused);
    }
    return 0;
}
