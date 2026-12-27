#include "game/ov002_choice_ids.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Self { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 side:1; u16 rest:1; };
struct State {
    char p0[0x494]; u32 start; u16 ring[128];
    char p1[0x10]; int state; int result; char p2[0xec];
    int id; int fusionCopy; u32 total; int sum; u32 count; int flag; int kinds[5];
};
extern struct State data_ov002_022ce1a8;
extern u16 data_ov002_022ce640[];

extern int Card_GetAttack(int id);
extern void Ov002_ShowPrompt(int player,int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(int order);
extern int Ov002_GetCurrentTurnEffectValue(int player,int slot,int effectId);
extern int Ov002_FindInExtraDeckById(int player,int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_QueueCommand(u16 command,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void func_ov002_021e15b4(int player,int id,int all,int flag);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player,int copy,int);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Self *effect,int);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int cardId,int use);
/* Original passes the player value as the opaque callback context. */
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination,const char *format,int value);
int Ov002_ResolveDelayedFusionFromDeck(struct Self *self,int arg1) {
 char text[256];
 int player=self->owner ^ self->side;
 if (self->mode==0) {
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
 if (!data_ov002_022cf08c.players[self->owner & 1].extraCount) return 0;
 if (!data_ov002_022cf08c.players[self->owner & 1].deckCount) return 0;
 if (Ov002_CountListableCards(player,self->id,0)==0) {
 Ov002_ShowPrompt(player,MSG_NO_SUMMON); return 0x6e;
 }
 Ov002_ShowPrompt(self->owner,MSG_CHOOSE_FUSION); return 0x7f;
 case 0x7f: Ov002_OpenCardList(player,LIST_CHOOSE_ONE,self->id,0); return 0x7e;
 case 0x7e: {
 Ov002CardWord *p;
 data_ov002_022ce1a8.id=((Ov002CardWord *)Ov002_GetChosenListCard())->id;
 p=(Ov002CardWord *)Ov002_GetChosenListCard();
 data_ov002_022ce1a8.fusionCopy=((Ov002CardWord *)Ov002_GetChosenListCard())->index*2+p->player;
 data_ov002_022ce1a8.total=Ov002_GetFusionMaterialCount(data_ov002_022ce1a8.id);
 data_ov002_022ce1a8.flag=1;
 data_ov002_022ce1a8.count=0;
 Ov002_LoadFusionRequirements();
 Ov002_RequestShowSelection(1-player,self->id,data_ov002_022ce1a8.id);
 return 0x7d;
 }
 case 0x7d:
 if (data_ov002_022ce1a8.id==0x1a4e) Ov002_ShowPrompt(player,MSG_CHOOSE_MATERIALS);
 else {Ov002_FormatDialogNumber(text,(const char *)MSG_CHOOSE_MATERIAL_COUNT,
         data_ov002_022ce1a8.total);Ov002_ShowPrompt(player,(int)text);}
 return 0x7c;
 case 0x7c: {
 u32 left;
 int id=data_ov002_022ce1a8.id;
 if (id==0x1a4e && data_ov002_022ce1a8.count>=2) {Ov002_OpenCardList(player,0x48,self->id,id);return 0x7b;}
 if (id==0x157e) {Ov002_OpenCardList(player,0xb,self->id,id);return 0x7b;}
 left=data_ov002_022ce1a8.total-data_ov002_022ce1a8.count;
 if (left==Ov002_CountListableCards(player,self->id,id)) {
 if (left>=0x20) left=0x20;
 Ov002_OpenCardList(player,left+6,self->id,data_ov002_022ce1a8.id); return 0x7b;
 } else Ov002_OpenCardList(player,LIST_CHOOSE_ONE,self->id,data_ov002_022ce1a8.id);
 return 0x7b;
 }
 case 0x7b: {
 u32 i=0,n=data_ov002_022cf08c.dialogResult;
 for (;i<n;i++) {
 Ov002CardWord *p;
 Ov002_SelectListCardByOrder(i+1);
 Ov002_MatchFusionMaterialCard(((Ov002CardWord *)Ov002_GetChosenListCard())->id,1);
 p=(Ov002CardWord *)Ov002_GetChosenListCard();
 data_ov002_022ce1a8.ring[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.count)&0x7f]=((Ov002CardWord *)Ov002_GetChosenListCard())->index*2+p->player;
 data_ov002_022ce1a8.count++;
 n=data_ov002_022cf08c.dialogResult;
 }
 if (data_ov002_022ce1a8.count<data_ov002_022ce1a8.total) return 0x7c;
 if (data_ov002_022ce1a8.id==0x1a4e) {
 if (data_ov002_022ce1a8.count==2 && data_ov002_022ce1a8.count-n<2) {
 data_ov002_022ce1a8.kinds[1]=7;
 if (Ov002_CountListableCards(player,self->id,data_ov002_022ce1a8.id)) return 0x7c;
 }
 data_ov002_022ce1a8.total=data_ov002_022ce1a8.count;
 }
 return 0x7a;
 }
 case 0x7a:
 data_ov002_022ce1a8.total=data_ov002_022ce1a8.count;
 data_ov002_022ce1a8.count=0;
 func_ov002_021e2a4c();
 case 0x79:
 if (data_ov002_022ce1a8.count<data_ov002_022ce1a8.total) {
 int materialCopy=data_ov002_022ce640[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.count)&0x7f];
 Ov002_QueueRemoveFromPlayOrSendToGrave(player,materialCopy,0);
 Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,3,materialCopy);
 data_ov002_022ce1a8.count++;
 return 0x79;
 }
 func_ov002_021e2b6c();
 Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,0x41,(u16)data_ov002_022ce1a8.id);
 return 0x6d;
 case 0x6e: func_ov002_0226af64(1-player);return 0x6d;
 case 0x6d: Ov002_QueueDeckShuffle(player);return 0;
 }
 } else {
 switch (data_ov002_022ce1a8.state) {
 case 0x80: {
 int idx;
 Ov002CardWord *card;
 u32 next;
 data_ov002_022ce1a8.id=Ov002_GetCurrentTurnEffectValue(self->owner,self->slot,self->id);
 idx=Ov002_FindInExtraDeckById(player,data_ov002_022ce1a8.id);
 if (idx<0) return 0;
 card=&data_ov002_022cf08c.players[player&1].extra[idx];
 data_ov002_022ce1a8.fusionCopy=card->index*2+card->player;
 data_ov002_022ce1a8.total=0;
 data_ov002_022ce1a8.sum=0;
 if (!Ov002_CanActivateSpecialSummonWithFreeZone(self,arg1) || Ov002_CountActiveCards(0x197a)) {
 func_ov002_021e15b4(self->owner,data_ov002_022ce1a8.id,0,0);return 0;
 }
 next=data_ov002_022cf08c.players[self->owner&1].slots[self->slot].chain;
 while (next) {
 Ov002Node *p = &data_ov002_022cf08c.nodes[next];
 int materialCopy;
 next=p->next;
 if (p->kind==3 && p->pair==self->id) {
 materialCopy=p->value;
 if (data_ov002_022ce1a8.id==0x18fb) {
     data_ov002_022ce1a8.sum+=Card_GetAttack(data_ov002_022cf08c.records[materialCopy].id);
 }
 data_ov002_022ce1a8.ring[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.total)&0x7f]=materialCopy;
 Ov002_QueueCommand((u16)((player?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_RECORD_FUSION_MATERIAL),0x10,
         (u16)data_ov002_022ce1a8.total,(u16)materialCopy);
 data_ov002_022ce1a8.total++;
 }
 }
 Ov002_QueueCommand((u16)((player?DUEL_CMD_PLAYER_BIT:0)|DUEL_CMD_SHOW_FUSION),
         (u16)data_ov002_022ce1a8.id,(u16)data_ov002_022ce1a8.fusionCopy,
         (u16)data_ov002_022ce1a8.total);
 data_ov002_022ce1a8.result=Ov002_FindFreeMonsterZone(player);
 func_ov002_0227acc8(player,card,1,(self->id<<16)|1);
 return 0x7f;
 }
 case 0x7f:
 Ov002_QueueAddSlotEffect(player,data_ov002_022ce1a8.result,(u16)((unsigned char)self->owner|((unsigned char)self->slot<<8)),7,0);
 return 0;
 }
 }
 return 0;
}
