#include "../game/ov002_duel.h"

struct Self { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 side:1; u16 rest:1; };
struct State { char p0[0x494]; u32 start; u16 ring[128]; char p1[0x10]; int state; int result; char p2[0xec]; int id; int number; u32 total; int sum; u32 count; int flag; int kinds[5]; };
extern struct State data_ov002_022ce1a8;
extern u16 data_ov002_022ce640[];

extern int Card_GetAttack(int);
extern void func_ov002_021ae320(int,int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern void func_ov002_021aff1c(int);
extern int func_ov002_021b40c4(int,int,int);
extern int Ov002_FindInExtraDeckById(int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021e15b4(int,int,int,int);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int,int,int);
extern void Ov002_QueueDeckShuffle(int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_021ff2cc(struct Self *,int);
extern int func_ov002_0223b378(int);
extern void func_ov002_0223b494(void);
extern int func_ov002_0223b4dc(int,int);
/* Original passes the player value as the opaque callback context. */
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern void func_ov002_0226af64(int);
extern void func_ov002_0226afe0(int,int,int);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_0229ce00(char *,const char *,int);
int func_ov002_0223d0fc(struct Self *self,int arg1) {
 char text[256];
 int player=self->owner ^ self->side;
 if (self->mode==0) {
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
 if (!data_ov002_022cf08c.players[self->owner & 1].extraCount) return 0;
 if (!data_ov002_022cf08c.players[self->owner & 1].deckCount) return 0;
 if (Ov002_CountListableCards(player,self->id,0)==0) {
 func_ov002_021ae320(player,0x122); return 0x6e;
 }
 func_ov002_021ae320(self->owner,0x5b); return 0x7f;
 case 0x7f: Ov002_OpenCardList(player,6,self->id,0); return 0x7e;
 case 0x7e: {
 Ov002CardWord *p;
 data_ov002_022ce1a8.id=((Ov002CardWord *)Ov002_GetChosenListCard())->id;
 p=(Ov002CardWord *)Ov002_GetChosenListCard();
 data_ov002_022ce1a8.number=((Ov002CardWord *)Ov002_GetChosenListCard())->index*2+p->player;
 data_ov002_022ce1a8.total=func_ov002_0223b378(data_ov002_022ce1a8.id);
 data_ov002_022ce1a8.flag=1;
 data_ov002_022ce1a8.count=0;
 func_ov002_0223b494();
 func_ov002_0226afe0(1-player,self->id,data_ov002_022ce1a8.id);
 return 0x7d;
 }
 case 0x7d:
 if (data_ov002_022ce1a8.id==0x1a4e) func_ov002_021ae320(player,0x5c);
 else {func_ov002_0229ce00(text,(const char *)0xc,data_ov002_022ce1a8.total);func_ov002_021ae320(player,(int)text);}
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
 } else Ov002_OpenCardList(player,6,self->id,data_ov002_022ce1a8.id);
 return 0x7b;
 }
 case 0x7b: {
 u32 i=0,n=data_ov002_022cf08c.dialogResult;
 for (;i<n;i++) {
 Ov002CardWord *p;
 func_ov002_021aff1c(i+1);
 func_ov002_0223b4dc(((Ov002CardWord *)Ov002_GetChosenListCard())->id,1);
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
 int card=data_ov002_022ce640[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.count)&0x7f];
 Ov002_QueueRemoveFromPlayOrSendToGrave(player,card,0);
 Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,3,card);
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
 data_ov002_022ce1a8.id=func_ov002_021b40c4(self->owner,self->slot,self->id);
 idx=Ov002_FindInExtraDeckById(player,data_ov002_022ce1a8.id);
 if (idx<0) return 0;
 card=&data_ov002_022cf08c.players[player&1].extra[idx];
 data_ov002_022ce1a8.number=card->index*2+card->player;
 data_ov002_022ce1a8.total=0;
 data_ov002_022ce1a8.sum=0;
 if (!func_ov002_021ff2cc(self,arg1) || Ov002_CountActiveCards(0x197a)) {
 func_ov002_021e15b4(self->owner,data_ov002_022ce1a8.id,0,0);return 0;
 }
 next=data_ov002_022cf08c.players[self->owner&1].slots[self->slot].chain;
 while (next) {
 Ov002Node *p = &data_ov002_022cf08c.nodes[next];
 int number;
 next=p->next;
 if (p->kind==3 && p->pair==self->id) {
 number=p->value;
 if (data_ov002_022ce1a8.id==0x18fb) data_ov002_022ce1a8.sum+=Card_GetAttack(data_ov002_022cf08c.records[number].id);
 data_ov002_022ce1a8.ring[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.total)&0x7f]=number;
 Ov002_QueueCommand((u16)((player?0x8000:0)|0x4c),0x10,(u16)data_ov002_022ce1a8.total,(u16)number);
 data_ov002_022ce1a8.total++;
 }
 }
 Ov002_QueueCommand((u16)((player?0x8000:0)|0x4d),(u16)data_ov002_022ce1a8.id,(u16)data_ov002_022ce1a8.number,(u16)data_ov002_022ce1a8.total);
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
