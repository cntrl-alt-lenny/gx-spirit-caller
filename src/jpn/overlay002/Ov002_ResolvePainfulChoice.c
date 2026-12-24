#include "../game/ov002_duel.h"

struct F02201a40_F2 { u16 bit0:1; u16 pad:5; u16 tag6:6; u16 rest:4; };
struct F02201a40_Self { u16 f0; struct F02201a40_F2 f2; u16 low:2; u16 blocked:1; u16 high:13; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern int Card_GetName(int a0);
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021ae350(int a,const char *src);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int Ov002_GetCardWordByCopy(int unused0);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueReorderDeckCardFromList(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_02201950(struct F02201a40_Self *self,int arg1);
extern void func_ov002_0226b0c4(int arg0,int arg1,const u16 *arg2,int arg3);
int Ov002_ResolvePainfulChoice(struct F02201a40_Self *self,int arg1) {
 u16 cards[5];
 int i;
 if(self->blocked) return 0;
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  if(!func_ov002_02201950(self,arg1)) return 0;
  func_ov002_021ae320(self->f2.bit0,0x2b); return 0x7f;
 case 0x7f:
  Ov002_OpenCardList(self->f2.bit0,0xb,self->f0,0); return 0x7e;
 case 0x7e:
  Ov002_QueueReorderDeckCardFromList(self->f2.bit0); return 0x7d;
 case 0x7d:
  for(i=0;i<5;i++) cards[i]=data_ov002_022cf08c.players[self->f2.bit0 & 1].deck[i].id;
  func_ov002_0226b0c4(1-self->f2.bit0,self->f0,cards,5); return 0x7c;
 case 0x7c:
  func_ov002_021ae350(self->f2.bit0,(const char *)Card_GetName(data_ov002_022cf08c.replyValues[0])); return 0x7b;
 case 0x7b:
  Ov002_AddDeckCardToHand(self->f2.bit0,Ov002_GetCardWordByCopy(data_ov002_022cf08c.replyValues[1])); return 0x7a;
 case 0x7a:
  Ov002_SendDeckTopToGrave(self->f2.bit0,4,0); return 0x64;
 case 0x64:
  Ov002_QueueDeckShuffle(self->f2.bit0); return 0x63;
 }
 return 0;
}
