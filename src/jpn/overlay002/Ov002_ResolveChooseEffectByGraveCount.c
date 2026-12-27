#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 kind:6; u16 rest:4; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; u16 f6,f8,fa,choice; };
typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct State { char pad[0x5a8]; int phase,count,mask; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_GetEffectOptionMessage(int id,int index);
extern int Ov002_AskFromFourOptions(int text,int first,int second,int third,int fourth,int flags);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern int func_ov002_0222a8e0(struct Node *effect);
extern int Ov002_ResolveLifePointChanges(Self02210104 *effect,int unused1);
int Ov002_ResolveChooseEffectByGraveCount(struct Node *self,int unused) {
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
                int a=Ov002_GetEffectOptionMessage(self->id,0);
                int b=Ov002_GetEffectOptionMessage(self->id,1);
                int c=Ov002_GetEffectOptionMessage(self->id,2);
                Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT,a,b,c,0,~data_ov002_022ce1a8.mask);
            }
            return 126;
        case 126:
            self->choice=data_ov002_022cf08c.dialogResult;
            Ov002_RequestShowSelection(1-self->f2.player,self->id,data_ov002_022cf08c.dialogResult);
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
        return Ov002_ResolveLifePointChanges((Self02210104 *)self,unused);
    }
    return 0;
}
