#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef struct {
 u16 f0;
 u16 side:1; u16 rest2:15;
 u16 pad4:2; u16 blocked:1; u16 rest4:13;
 u16 low6:8; u16 count:8;
 u16 slots[3];
} State;
typedef struct { unsigned int id:13; unsigned int low:1; unsigned int pad:8; unsigned int high:8; unsigned int rest:2; } Card;
typedef struct { char pad[0x5a8]; int phase; int selected; } Global;
typedef struct { char pad[0xd78]; int result; } Command;
typedef struct { char pad[0xb0]; u16 id; } Selection;
extern Global data_ov002_022ce288;
extern char data_ov002_022cf16c[];
extern Command data_ov002_022d016c;
extern Selection data_ov002_022d0e6c;
extern char *Card_GetName(int id);
extern int Card_IsMonster(int id);
extern void Ov002_ShowPrompt(int player,int text);
extern void Ov002_ShowOpponentSelection(int player,const char *selection);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void *Ov002_GetCardWordByCopy(int copy);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueShowTargetCopy(int player,int area,int copy);
extern int Ov002_CanActivateSummonOneWithTwoNonMonsters(State *p,int unused1);
extern int Ov002_GetHandActionByCardKind(int side,int kind,int slot);
extern void func_ov002_022592ec(int filter);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestChoiceFromSuppliedCards(int player,int effectId,const u16 *cards,
        int count);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatDialogNumber(char *destination,const char *format,int value);
int Ov002_ResolveChosenOne(State *self,int arg1) {
 char buf[0x100];
 int i,idx;
 u16 temp;
 Card *card;
 if(self->blocked) return 0;
 switch(data_ov002_022ce288.phase) {
 case 0x80:
  if(!Ov002_CanActivateSummonOneWithTwoNonMonsters(self,arg1)) return 0;
  self->count=0;
  Ov002_ShowPrompt(self->side,0x49);
  func_ov002_022592ec((int)Ov002_GetHandActionByCardKind);
  return 0x7f;
 case 0x7f:
  if(!Ov002_IsTargetPicked()) return 0x80;
  idx=data_ov002_022d016c.result;
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,HAND,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7e;
 case 0x7e:
  Ov002_FormatDialogNumber(buf,(const char *)0x4b,2);
  Ov002_ShowPrompt(self->side,(int)buf);
  func_ov002_022592ec((int)Ov002_GetHandActionByCardKind);
  return 0x7d;
 case 0x7d:
  if(!Ov002_IsTargetPicked()) return 0x7e;
  idx=data_ov002_022d016c.result;
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,HAND,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7c;
 case 0x7c:
  Ov002_StartKind9CardSelection((int)Ov002_GetHandActionByCardKind);
  return 0x7b;
 case 0x7b:
  if(!Ov002_IsTargetPicked()) return 0x7c;
  idx=data_ov002_022d016c.result;
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868+0x120);
  Ov002_QueueShowTargetCopy(self->side,HAND,card[idx].high*2+card[idx].low);
  self->slots[self->count]=idx;
  self->count++;
  return 0x7a;
 case 0x7a:
  for(i=2;i>0;i--) {
   idx=Ov002_Random(i+1);
   temp=self->slots[idx];
   self->slots[idx]=self->slots[i];
   self->slots[i]=temp;
  }
  Ov002_RequestChoiceFromSuppliedCards(1-self->side,self->f0,self->slots,3);
  return 0x79;
 case 0x79:
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868);
  for(i=0;i<3;i++) {
   if(data_ov002_022d0e6c.id==((Card *)((char *)card+0x120))[self->slots[i]].id) {
    data_ov002_022ce288.selected=i;
    break;
   }
  }
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868+0x120);
  idx=self->slots[data_ov002_022ce288.selected];
  Ov002_QueueShowTargetCopy(self->side,HAND,card[idx].high*2+card[idx].low);
  return 0x78;
 case 0x78:
  card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868);
  Ov002_ShowOpponentSelection(self->side,
      Card_GetName(((Card *)((char *)card+0x120))[self->slots[data_ov002_022ce288.selected]].id));
  return 0x77;
 case 0x77:
  for(i=0;i<3;i++) {
   card=(Card *)(data_ov002_022cf16c+(self->side&1)*0x868+0x120);
   idx=self->slots[i];
   self->slots[i]=card[idx].high*2+card[idx].low;
  }
  for(i=0;i<3;i++) {
   if(i==data_ov002_022ce288.selected) continue;
   card=Ov002_GetCardWordByCopy(self->slots[i]);
   Ov002_SendHandCardToGrave(self->side,card,0);
  }
  return 0x76;
 case 0x76:
  card=Ov002_GetCardWordByCopy(self->slots[data_ov002_022ce288.selected]);
  if(Card_IsMonster(card->id)) func_ov002_0227adb8(self->side,card,1,0);
  else Ov002_SendHandCardToGrave(self->side,card,0);
  return 0;
 }
 return 0;
}
