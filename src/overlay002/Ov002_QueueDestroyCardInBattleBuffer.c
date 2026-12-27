#include "game/ov002_command_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct Raw { u32 value; };
typedef struct { u32 id:13; u32 side:1; u32 unused:8; u32 index:8; u32 rest:2; u16 f4,f6,f8,fa; u32 tail[2]; } Obj;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct S { int pad0[2]; int f8,fc,f10; int pad14[8]; int f34; } S;
typedef struct {
    unsigned long copy : 9;
    unsigned long side : 1;
    unsigned long index : 4;
    unsigned long flag : 1;
    unsigned long one : 1;
    unsigned long gap : 1;
    unsigned long other : 1;
    unsigned long sourcePlayer : 1;
    unsigned long type : 4;
    unsigned long zero : 1;
    unsigned long high : 8;
} Event;
extern int gOv002_Battle[];
extern Obj gOv002_SavedBattleSlots[];
extern S gOv002_BattleSides[];
extern int Ov002_GetBattleCardIdBeforeAliases(Obj *p);
extern int Card_IsToken(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int func_ov002_021badb0(S *p);
extern int func_ov002_021c1e44(Card021c1e44 *a0,int a1,int a2);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void func_ov002_021d9828(Event event,Obj *self,int a,int flags);
extern void Ov002_RecordEvent(int event,u32 details);
extern void Ov002_QueueDependentDepartures(Obj *self,int side,int index,int mode);
int Ov002_QueueDestroyCardInBattleBuffer(Card021c1e44 *card,int idx) {
 int side=idx==0 ? gOv002_Battle[0] : gOv002_Battle[1];
 int pos=idx==0 ? gOv002_Battle[7] : gOv002_Battle[8];
 Obj *obj=&gOv002_SavedBattleSlots[idx];
 int id=Ov002_GetBattleCardIdBeforeAliases(obj);
 int packed=obj->index*2+obj->side;
 if(func_ov002_021c1e44(card,side,pos)!=0) return 0;
 if(id!=0) {
  int flags=2;
  int toGrave=!Ov002_GoesToGrave(packed)==0 && Card_IsToken(id)==0;
  int different=card->flag0!=side;
  Event event={0};
  if(id==0x16f8) {
   if(func_ov002_021badb0(&gOv002_BattleSides[gOv002_Battle[0]^idx])!=0) toGrave=0;
  }
  event.copy=packed;
  event.side=side;
  event.index=pos;
  event.flag=obj->f6;
  event.other=obj->f8;
  event.sourcePlayer=side^different;
  event.one=1;
  event.zero=0;
  event.type=(toGrave != 0) ? 14 : 15;
  if(different) flags|=1;
  Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0)|DUEL_CMD_DESTROY_CARD),(u16)((pos&0xff)|
          0xff00),(u16)((unsigned char)event.type|((unsigned char)((unsigned char)(different&0xf)|
          ((unsigned char)(event.zero&0xf)<<4))<<8)),(u16)event.copy);
  func_ov002_021d9828(event,obj,0,0);
  if(Card_IsToken(id)==0) Ov002_RecordEvent(0x1b,((struct Raw *)&event)->value);
  if(toGrave) flags|=0x1000000;
  Ov002_QueueDependentDepartures(obj,side,pos,flags);
  return 1;
 }
 return 0;
}

