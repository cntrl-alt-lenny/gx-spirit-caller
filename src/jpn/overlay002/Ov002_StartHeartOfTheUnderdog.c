#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

typedef struct { char pad[0x5b4]; int state; char pad2[0x1c]; u32 count; char pad3[4]; unsigned char kinds[1]; } State;
typedef struct { u32 id:9; u32 side:1; u32 rest:22; } Entry;
extern State gOv002_Chain;
extern Entry gOv002_Chain_EventDetails[];

extern int gOv002_PlayerTypes[];

extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_CanActivateEffect(struct Ov002Effect *effect, struct Ov002Effect *context);
extern int Card_GetFrame(int id);
extern int Ov002_FindInHand(u32 player, u32 copy);
extern int Ov002_AiAnswerEffectPrompt(struct Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question,int copy);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_QueueShowHandCard(int player,int copy);
struct Ov002Effect;
int Ov002_StartHeartOfTheUnderdog(Ov002Effect *self, struct Ov002Effect *arg) {
    u32 i;
    unsigned char *kind;
    Entry *entry;
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_QueueSetSlotFlag(self->player,self->slot,5,0);
        if (Ov002_CanActivateEffect(self,arg)==0) return -1;
        i=0;
        kind=(unsigned char *)&gOv002_Chain;
        if(i<gOv002_Chain.count) {
            entry=gOv002_Chain_EventDetails;
            do {
                if (kind[0x5dc]==25 && entry->side==self->player && Card_GetFrame(gOv002_Duel.records[entry->id].id)==0 && Ov002_FindInHand(self->player,entry->id)>=0) {
                    self->targets[0]=entry->id;
                    gOv002_Chain.state++;
                    return 0;
                }
                i++;
                kind++;
                entry++;
            } while(i<gOv002_Chain.count);
        }
        return -1;
    case 1:
        if(gOv002_PlayerTypes[self->player]==1) {
            gOv002_Duel.dialogResult=Ov002_AiAnswerEffectPrompt(self);
        } else {
            Ov002_AskYesNoAboutCard(250,self->copy);
        }
        gOv002_Chain.state++;
        return 0;
    case 2:
        if(gOv002_Duel.dialogResult==0) return -1;
        Ov002_QueueCardActivation(self->player,self->slot,self->copy);
        Ov002_QueueShowHandCard(self->player,self->targets[0]);
        gOv002_Chain.state++;
        return 0;
    default: return 1;
    }
}
