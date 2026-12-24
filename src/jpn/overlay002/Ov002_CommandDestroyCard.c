#include "../game/ov002_duel.h"

struct Rec { unsigned id:13; unsigned flag13:1; unsigned mid:8; unsigned hi:8; };
typedef struct { unsigned id:13; unsigned owner:1; unsigned f14:1; unsigned f15:2; unsigned f17:1; unsigned f18:1; unsigned f19:1; unsigned f20:1; unsigned f21:1; unsigned hi:8; unsigned rest:2; } Card;
typedef struct { u16 flags, kind, dest, arg; char pad[0x804]; int active,state,pad814; Card card; } State;
typedef struct { u16 player:1; u16 kind:5; u16 extra:8; u16 flag:1; u16 mode:1; } Record;
extern State data_ov002_022ce870;
extern struct Rec data_ov002_022cf088;

extern int data_ov002_022cd65c[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern int func_0202efa8(int x);
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int a0,int a1,int a2,int a3,int a4);
extern int Ov002_CardHasAttribute(int a,int b);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern int Ov002_FindInDeck(int side,int id);
extern int Ov002_FindInExtraDeck(int side,int id);
extern int Ov002_FindInHand(unsigned int a,unsigned int b);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_PlaceCardAt(int arg0,int kind,int v,struct Rec *p);
extern int Ov002_IsCardActiveAt(int a0,int a1,int a2);
extern void Ov002_AddToActiveCardCounters(int player,int arg1,int arg2);
extern void Ov002_SetActiveCardFlag5(int player,int arg);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetRawCardIdAt(int player,int kind,int extra);
extern int Ov002_GetBattlePositionAt(int player,int kind,int extra);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int func_ov002_0229acd0(int a,int b,int c,int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandDestroyCard(void) {
 int side=(data_ov002_022ce870.flags & 0x8000)?1:0;
 int kind=data_ov002_022ce870.kind;
 int dest=data_ov002_022ce870.dest;
 int is15=(u8)dest==15;
 int slot=(u8)kind;
 int extra=(u8)(kind>>8);
 u8 sub=dest>>8;
 int dk=(u8)dest;
 int clear=dk==13 || dk==12;
 int low=(u8)(sub&15);
 int high=(u8)((sub&0xf0)>>4);
 int arg=data_ov002_022ce870.arg;
 Record a,b;
 switch(slot) {
 case 13: extra=Ov002_FindInDeck(side,arg); break;
 case 12: extra=Ov002_FindInExtraDeck(side,arg); break;
 case 11: extra=Ov002_FindInHand(side,arg); break;
 }
 switch(data_ov002_022ce870.state) {
 case 0: data_ov002_022ce870.state++; return;
 case 1: {
 Card *q=Ov002_GetCardWord(side,slot,extra);
 int n=((Card *)Ov002_GetCardWord(side,slot,extra))->hi*2+q->owner;
 if(n) func_ov002_0229acd0(0x1d,side,(u16)((u8)slot|((u8)extra<<8)),clear?0:n);
 else data_ov002_022ce870.active=0;
 data_ov002_022ce870.state++;
 return;
 }
 case 2:
 if(Ov002_IsScreenCommandBusy(0x1d)) return;
 if(clear) {
 Card *p=Ov002_GetCardWord(side,slot,extra);
 p->f18=0; p->f19=0; p->f17=0; p->f20=0; p->f14=0; p->f21=0;
 Ov002_CopyCardWord((int *)&data_ov002_022cf088,(int *)p);
 } else {
 Card *p=Ov002_GetCardWord(side,slot,extra);
 p->f18=low; p->f19=1; p->f17=0; p->f20=0;
 if(high) p->f14=0;
 if(is15) p->f21=0;
 if(dk==14 && !Card_IsToken(p->id)) {
 if(slot<5 && high==0 && Card_IsMonster(p->id)) {
 if(side==p->owner) data_ov002_022cf08c.players[side&1].slots[11].flags|=0x2000000;
 if((int)Card_GetLevel(p->id)>=8) func_ov002_021b1e40(side,11,1,0x165a,0);
 Ov002_AddToActiveCardCounters(0,0x14bf,1<<(p->owner<<3));
 Ov002_AddToActiveCardCounters(1,0x14bf,1<<(p->owner<<3));
 if(Ov002_CardHasAttribute(p->id,4)) Ov002_SetActiveCardFlag5(side,0x1762);
 if(func_0202efa8(p->id)) {
 int i=5;
 for(;i<10;++i) if(Ov002_IsCardActiveAt(side,i,0x1972)) func_ov002_021b1e40(side,i,1,0x1972,0);
 }
 }
 Ov002_AddToActiveCardCounters(0,0x1361,1<<(p->owner<<3));
 Ov002_AddToActiveCardCounters(1,0x1361,1<<(p->owner<<3));
 if(Card_IsMonster(p->id)) Ov002_SetActiveCardFlag5(1-p->owner,0x1574);
 }
 if(is15 && !Card_IsToken(p->id)) {
 Ov002_AddToActiveCardCounters(0,0x16da,1);
 Ov002_AddToActiveCardCounters(1,0x16da,1);
 }
 Ov002_CopyCardWord((int *)&data_ov002_022cf088,(int *)p);
 }
 if(side==(data_ov002_022cd65c[1]^1) && low) {
 func_ov002_021b0b24(13,1);
 if(slot<=4) func_ov002_021b0b24(14,1);
 if(is15 && !Card_IsToken(Ov002_GetRawCardIdAt(side,slot,extra))) {
 func_ov002_021b0b24(0x26,1);
 if(Card_IsMonster(data_ov002_022ce870.card.id)) func_ov002_021b0b24(0x27,1);
 }
 }
 a.player=(u16)side;
 a.kind=(u16)slot;
 a.extra=(u16)extra;
 a.mode=(u16)Ov002_GetBattlePositionAt(side,slot,extra);
 a.flag=(u16)func_ov002_021c97ac(side,slot,extra);
 b.player=(u16)data_ov002_022ce870.card.owner;
 b.kind=(u16)dk;
 b.extra=(u16)(dk==13?0:1);
 Ov002_RemoveCardAt(a.player,a.kind,extra);
 Ov002_PlaceCardAt(b.player,b.kind,is15?0:b.extra,&data_ov002_022cf088);
 b.mode=(u16)Ov002_GetBattlePositionAt(b.player,b.kind,b.extra);
 b.flag=(u16)func_ov002_021c97ac(b.player,b.kind,b.extra);
 func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.hi*2+data_ov002_022ce870.card.owner)|0x50000,*(u16 *)&a,*(u16 *)&b);
 data_ov002_022ce870.state++;
 return;
 case 3:
 if(low && slot+extra<=10) func_ov002_0229acd0(0x4a,side,data_ov002_022ce870.card.id,0);
 data_ov002_022ce870.state++; return;
 case 4:
 if(Ov002_IsScreenCommandBusy(0x4a)==0) data_ov002_022ce870.active=0;
 break;
 }
}
