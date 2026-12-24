#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 a:1; u16 b:13; u16 c:1; u16 d:1; } S021ff3bc;
struct State { char pad[0x5a8]; int state, count, selected; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern char *Card_GetTypeName(int);
extern char *Card_GetAttributeName(int);
extern unsigned int Card_GetAttribute(int);
extern void func_ov002_021ae320(int,int);
extern int Ov002_AskYesNo(int);
extern int Ov002_FindFreeMonsterZone(int);

extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_021ff37c(S021ff3bc *, int);
extern int func_ov002_022106c4(int,int,int);
extern void func_ov002_02259204(int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int,void *,int,int);
extern void Ov002_AiPickTarget(int,int,int (*)(int,int,int));
extern void Ov002_FormatText(char *, const char *, const char *);
int func_ov002_02210720(S021ff3bc *self, int arg1) {
 int player=self->a ^ self->c;
 int count=1;
 char buf[0x100];
 switch (self->id) {
 case 0x12ca: count=2; break;
 case 0x16fd: count=5; break;
 }
 switch(data_ov002_022ce1a8.state) {
 case 128: { 
  int result;
  data_ov002_022ce1a8.count=0;
  result=func_ov002_021ff37c(self,arg1);
  if (!result) return 0;
  func_ov002_021e2a4c();
  return 127;
 }
 case 127:
  if (!func_ov002_021ff37c(self,arg1)) return 100;
  if (data_ov002_022cd664[self->a]==1) {
   data_ov002_022cf08c.dialogResult=1;
  } else if (data_ov002_022ce1a8.count==0) {
   int type=0;
   int attr=0;
   switch(self->id) {
   case 0x12a4: type=10; break;
   case 0x12ca: type=1; break;
   case 0x153b: type=2; break;
   case 0x1572: attr=2; break;
   case 0x16f6: type=4; break;
   case 0x1715: type=9; break;
   case 0x1879: type=1; break;
   case 0x19ac: type=7; break;
   case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e: attr=Card_GetAttribute(self->id); break;
   case 0x1a31: type=17; break;
   case 0x1aa1: type=9; break;
   }
   if (type || attr) {
    if (type) Ov002_FormatText(buf,(const char *)0x24,Card_GetTypeName(type));
    if (attr) Ov002_FormatText(buf,(const char *)0x24,Card_GetAttributeName(attr));
    func_ov002_021ae320(self->a,(int)buf);
   } else func_ov002_021ae320(player,0x11e);
   data_ov002_022cf08c.dialogResult=1;
  } else Ov002_AskYesNo(0x23);
  return 126;
 case 126:
  if (!data_ov002_022cf08c.dialogResult) return 100;
  if (data_ov002_022cd664[player]==1) Ov002_AiPickTarget(player,self->id,func_ov002_022106c4);
  else func_ov002_02259204((int)func_ov002_022106c4);
  return 125;
 case 125:
  if (Ov002_IsTargetPicked()) {
   int slot=data_ov002_022cf08c.selectedIndex;
   int special=0;
   Ov002CardWord *cards;
   if (self->id==0x165b) special=1;
   data_ov002_022ce1a8.selected=Ov002_FindFreeMonsterZone(player);
   cards=data_ov002_022cf08c.players[player & 1].hand;
   func_ov002_0227acc8(player,&cards[slot],1,(u16)special|((unsigned)self->id<<16));
   if (++data_ov002_022ce1a8.count>=count) return 100;
  }
  return 127;
 case 100:
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
