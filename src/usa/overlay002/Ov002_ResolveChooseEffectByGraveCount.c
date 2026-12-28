#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 kind:6; u16 rest:4; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; u16 f6,f8,fa,choice; };
typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct State { char pad[0x5a8]; int phase,count,mask; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_GetEffectOptionMessage(int id,int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern int Ov002_ResolveGrantSelfExtraAttack(struct Node *effect);
struct Ov002Effect;
extern int Ov002_ResolveLifePointChanges(Self02210104 *effect, struct Ov002Effect *unused1);
int Ov002_ResolveChooseEffectByGraveCount(struct Node *self, struct Ov002Effect *unused) {
    if (self->f2.kind == 6) {
        int count=Ov002_CountInGrave(self->f2.player,self->id);
        switch(gOv002_Chain.phase) {
        case 128: {
            int player=self->f2.player;
            int idx=self->f2.idx;
            int field=self->f4.field;
            Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[idx].card;
            if (field != key->index*2+key->player) return 0;
            if (gOv002_Duel.players[player&1].slots[idx].active==0) return 0;
            if (count==0) return 0;
            gOv002_Chain.count=0;
            gOv002_Chain.mask=0;
            return 127;
        }
        case 127:
            if (gOv002_PlayerTypes[self->f2.player]==1) {
                int i;
                for(i=0;i<3;i++) {
                    if (!(gOv002_Chain.mask & (1<<i))) {
                        gOv002_Duel.dialogResult=i;
                        return 126;
                    }
                }
            } else {
                int a=Ov002_GetEffectOptionMessage(self->id,0);
                int b=Ov002_GetEffectOptionMessage(self->id,1);
                int c=Ov002_GetEffectOptionMessage(self->id,2);
                Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT,a,b,c,0,~gOv002_Chain.mask);
            }
            return 126;
        case 126:
            self->choice=gOv002_Duel.dialogResult;
            Ov002_RequestShowSelection(1-self->f2.player,self->id,gOv002_Duel.dialogResult);
            return 125;
        case 125:
            gOv002_Chain.mask |= 1<<self->choice;
            if(count>3) count=3;
            gOv002_Chain.count++;
            if(gOv002_Chain.count<count) return 127;
            Ov002_QueueSetSlotCounter(self->f2.player,self->f2.idx,gOv002_Chain.mask);
            return 0;
        }
    } else if (self->f2.kind==15) {
        return Ov002_ResolveGrantSelfExtraAttack(self);
    } else if (self->f2.kind==22) {
        return Ov002_ResolveLifePointChanges((Self02210104 *)self,unused);
    }
    return 0;
}
