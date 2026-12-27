#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 side:1; u16 slot:5; u16 pad:10; u16 p4:6; u16 index:9; u16 top:1; u16 f6; u16 f8; } Self;
typedef struct { char pad[0x5b4]; int state; char pad2[0x1c]; u32 count; char pad3[4]; unsigned char kinds[1]; } State;
typedef struct { u32 id:9; u32 side:1; u32 rest:22; } Entry;
extern State data_ov002_022ce1a8;
extern Entry data_ov002_022ce7a4[];

extern int data_ov002_022cd664[];

extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_CanActivateEffect(void *effect,void *context);
extern int Card_GetFrame(int id);
extern int Ov002_FindInHand(u32,u32);
extern int Ov002_AiAnswerEffectPrompt(Self *effect);
extern int Ov002_AskYesNoAboutCard(int question,int copy);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_QueueShowHandCard(int player,int copy);
int Ov002_StartHeartOfTheUnderdog(Self *self, void *arg) {
    u32 i;
    unsigned char *kind;
    Entry *entry;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_QueueSetSlotFlag(self->side,self->slot,5,0);
        if (Ov002_CanActivateEffect(self,arg)==0) return -1;
        i=0;
        kind=(unsigned char *)&data_ov002_022ce1a8;
        if(i<data_ov002_022ce1a8.count) {
            entry=data_ov002_022ce7a4;
            do {
                if (kind[0x5dc]==25 && entry->side==self->side && Card_GetFrame(data_ov002_022cf08c.records[entry->id].id)==0 && Ov002_FindInHand(self->side,entry->id)>=0) {
                    self->f8=entry->id;
                    data_ov002_022ce1a8.state++;
                    return 0;
                }
                i++;
                kind++;
                entry++;
            } while(i<data_ov002_022ce1a8.count);
        }
        return -1;
    case 1:
        if(data_ov002_022cd664[self->side]==1) {
            data_ov002_022cf08c.dialogResult=Ov002_AiAnswerEffectPrompt(self);
        } else {
            Ov002_AskYesNoAboutCard(250,self->index);
        }
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if(data_ov002_022cf08c.dialogResult==0) return -1;
        Ov002_QueueCardActivation(self->side,self->slot,self->index);
        Ov002_QueueShowHandCard(self->side,self->f8);
        data_ov002_022ce1a8.state++;
        return 0;
    default: return 1;
    }
}
