#include "../game/ov002_duel.h"

struct Self { unsigned short value; unsigned short side:1; unsigned short pad:11; unsigned short mode:2; unsigned short rest:2; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotsToGrave(int a,int b);
extern void Ov002_AddPlayerEffect(int player,int b,int c,int d);
extern int Ov002_EffectStillFitsSlot(int effect,int player,int slot);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveLastTurn(struct Self *self) {
    if(self->mode==0) {
        switch(data_ov002_022ce1a8.state) {
        case 0x80:
            if(data_ov002_022cf08c.flags & 1) return 0;
            data_ov002_022ce1a8.choice=0x10;
            if(Ov002_CountFittingSlots(self)==0) return 0x7d;
            Ov002_ShowPrompt(self->side,0x7c);
            Ov002_StartSlotSelection(self->side,self->value,(int)Ov002_EffectStillFitsSlot);
            return 0x7f;
        case 0x7f:
            if(Ov002_IsTargetPicked()==0) return 0x80;
            data_ov002_022ce1a8.choice=data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex;
            return 0x7e;
        case 0x7e:
            if(data_ov002_022ce1a8.choice<=4)
                Ov002_QueueAddSlotEffect(self->side,data_ov002_022ce1a8.choice,self->value,1,0);
            return 0x7d;
        case 0x7d: {
            int mask=-1;
            if(data_ov002_022ce1a8.choice!=0x10)
                mask &= ~(1 << (data_ov002_022ce1a8.choice + (self->side << 4)));
            Ov002_SendSlotsToGrave((int)self,mask);
            return 0x7c;
        }
        case 0x7c: {
            int i;
            for(i=0;i<2;i++) {
                int side=data_ov002_022cf08c.turnPlayer ^ i;
                Ov002Player *row = &data_ov002_022cf08c.players[side & 1];
                if(row->handCount!=0) {
                    Ov002_SendHandCardToGrave(side,&row->hand[0],0);
                    return 0x7c;
                }
            }
            return 0x7b;
        }
        case 0x7b:
            Ov002_AddPlayerEffect((1-self->side),self->value,1,0);
            return 0;
        }
    }
    return 0;
}
