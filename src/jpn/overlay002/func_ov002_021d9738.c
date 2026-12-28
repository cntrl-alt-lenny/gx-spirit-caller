#include "game/card_ids.h"
#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Rec {u32 id:13,side:1,b14:7,disabled:1,pos:8,rest:2;};
struct S021b4354 {struct Rec rec;u16 f4,f6,f8,head;int fc;u32 flags;};
struct Ov002Node0650 {u16 id,kind,value,next;};
union Event {u32 raw;struct {u32 id:9,side:1,index:4,f14:1,f15:1,f16:1,f17:1,other:1,kind:4,f23:1,rest:8;} b;};
struct Player { char pad[48]; struct S021b4354 cards[12]; struct Rec hand[80]; struct Rec deck[110]; struct Rec grave[276]; };
struct Field { u32 value; char pad[16]; };
struct Row { struct Field cells[12]; char pad[1912]; };
struct Count { int count; char pad[2148]; };
extern struct Count gOv002_HandCounts[],gOv002_Duel_GraveCount[];
struct Status { int attr; char pad[52]; };
extern struct Status gOv002_BattleSides_Type[];
extern struct Player gOv002_Duel[];
extern struct Row gOv002_Duel_SlotCounter[],gOv002_Duel_SlotFlags[];
extern char gOv002_Battle[],data_ov002_022d008c[];
extern struct Ov002Node0650 gOv002_Duel_EffectNodes[];
extern unsigned int Card_GetType(int id),Card_GetIcon(int id);
extern int Card_IsMonster(int id),Card_IsFusion(int id),Card_IsToken(int id),Card_IsSpirit(int id),
        Card_IsArchfiend(int id),Card_IsDestinyHero(int id),Card_IsRoid(int id);
extern int Ov002_GetEquippedSlot(int player,int slot);
extern u16 Ov002_GetLinkedBattleSlot(int sourcePlayer,int sourceSlot);
extern int Ov002_CountSlotEffects(int player,int slot,int effectId),Ov002_SlotHasEffect(int player,
        int slot,int effectId),Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value),
        Ov002_CopyHasEffect(int copy,int effectId);
struct Ov002Node;
extern struct Ov002Node *Ov002_FindNodeWhereFromSlot(struct S021b4354 *slot,
        int (*test)(struct Ov002Node0650 *, void *), void *context);
extern int Ov002_GetSlotCardId(int player,int slot),Ov002_FindInDeckById(int player,int),
        Ov002_IsCardActiveAt(int player,int slot,int id),Ov002_CountActiveCardsOf(int player,int id,
        int except);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
typedef struct Ov002Node0650 Link;
typedef void Context;
extern int func_ov002_021d9688(Link *, Context *ctx);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern int Ov002_QueueLoseLifePointsByEffect(int side,int amount,int check,int card);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_AddCountersToActiveCards(int cardId,int amount),func_ov002_02253a10(int player,
        int cardId),func_ov002_02253a84(int cardId);
#define WORD(p,o) (*(u32 *)((p)+(o)))
#define HALF(p,o) (*(u16 *)((p)+(o)))
#define SLOT(p,i) (&gOv002_Duel[(p)&1].cards[i].rec)
#define TOKEN(p) ((u16)((p)->side+(p)->pos*2))
#define PACK(s,t,k,id,mode) ((((u32)(s)<<31 & 0x80000000)|((u32)(t)<<25 & 0x7e000000)|(mode))|((u32)(k)<<16 & 0x1f0000)|(u16)(id))
void func_ov002_021d9738(union Event event,struct S021b4354 *self,int arg2,u32 flags) {
 int side=event.b.side;
 int index=event.b.index;
 int id=self->rec.id;
 int owner=self->rec.side;
 int pos=self->rec.pos;
 int token=owner+pos*2;
 int diff=event.b.other!=event.b.side;
 int normal=!event.b.f23;
 int kind=event.b.kind==14;
 int f15=event.b.f15;
 int f16=event.b.f16;
 int f19=(flags&0x80000)!=0;
 int f20=(flags&0x100000)!=0;
 int f21=(flags&0x200000)!=0;
 int f22=(flags&0x400000)!=0;
 int result=0;
 int type=event.b.f16?22:27;
 int attr;
 int p,allow;
 struct Rec *rec;
 struct Ov002Node0650 *node;
 u32 value;
 int i,j;
 if(f16) attr=gOv002_BattleSides_Type[WORD(gOv002_Battle,0x70)==token].attr;
 else attr=Ov002_GetSlotType(side,index);
 switch(id) {
case 0xfd6:
case 0x10d6:
case 0x10dd:
case 0x10df:
case 0x10e0:
case 0x10e7:
case 0x11e4:
case 0x13e9:
case 0x1467:
case 0x15b9:
case 0x16cc:
case 0x1796:
case 0x17a5:
case 0x1946:
result=normal && kind;
break;
case 0x12a4:
result=normal && kind && owner==side;
break;
case 0x1a8e:
result=normal && kind && !f16;
break;
case 0x191a:
result=self->f8 && normal && kind && (!f16 || WORD(gOv002_Battle,0x24)!=id);
break;
case 0x1a90:
if(!f16) break;
case 0x1174:
case 0x133b:
 if(normal && kind) {if((f16 && WORD(gOv002_Battle,0x24)==id) || ((self->flags>>5)&1)) result=1;else if(Ov002_SlotHasEffect(side,index,0x1174)) {result=1;event.raw|=0x800000;}}
break;
case 0x1185:
case 0x12a2:
case 0x1309:
case 0x13e3:
case 0x1687:
case 0x16f5:
case 0x17c5:
case 0x19fe:
result=kind;
break;
case 0x1294:
result=f15;
break;
case 0x165c:
result=f19 && f15 && kind && Ov002_GetEquippedSlot(side,index)!=0xffff && !(WORD(data_ov002_022d008c,0xd0)&1);
break;
case 0x14e9:
case 0x163f:
case 0x1aba:
result=f15 && kind;
break;
case 0x1a8f:
result=f15 && kind && !f16;
break;
case 0x1919:
case 0x194a:
if(owner!=side) break;
case 0x130b:
case 0x1333:
case 0x1335:
case 0x1339:
case 0x133a:
case 0x133c:
case 0x133e:
case 0x133f:
case 0x1342:
case 0x139d:
case 0x139e:
case 0x13c7:
case 0x14ab:
case 0x14dd:
case 0x14e7:
case 0x14f6:
case 0x152f:
case 0x156c:
case 0x156d:
case 0x1591:
case 0x1616:
case 0x1642:
case 0x16c7:
case 0x16c8:
case 0x17c3:
case 0x17d6:
case 0x17e5:
case 0x17e6:
case 0x1867:
case 0x188f:
case 0x18b7:
case 0x18c5:
case 0x18f4:
case 0x18f7:
case 0x1939:
case 0x1950:
case 0x196a:
case 0x19c5:
case 0x1a94:
case 0x1b18:
case 0x1b19:
case 0x1b45:
case 0x1b46:
case 0x1b47:
case 0x1b48:
case 0x1b49:
case 0x1b4a:
result=f16 && f15 && kind;
break;
case 0x13ad:
case 0x13b0:
case 0x13b4:
case 0x1612:
case 0x172f:
result=f16 && f15;
break;
case 0x174e:
case 0x1a07:
result=f16 && f15 && kind && WORD(gOv002_Battle,0x24)!=id;
break;
case 0x1914:
result=f15 && self->f8 && normal && (!f16 || WORD(gOv002_Battle,0x24)!=id);
break;
case 0x16f6:
case 0x1869:
case 0x18aa:
case 0x1951:
result=normal && f15 && kind;
break;
case 0x19d2:
result=!self->f8 && self->f6 && f15 && !f16 && kind;
break;
case 0x1435:
case 0x1543:
case 0x1544:
case 0x1a5d:
result=!self->f8 && f15 && kind;
break;
case 0x1a7d:
result=!self->f8 && f15 && kind && diff && !Card_IsMonster(arg2);
break;
case 0x18d7:
if(!self->f8 && f15 && !((gOv002_Duel_SlotFlags[side&1].cells[index].value>>6)&1)) result=3;
break;
case 0x150d:
if(f19 && f15 && Ov002_GetEquippedSlot(side,index)!=0xffff && !((gOv002_Duel_SlotFlags[side&1].cells[index].value>>6)&1)) result=3;
break;
case 0x1514:
if(f19 && f15 && Ov002_GetEquippedSlot(side,index)!=0xffff && !(WORD(data_ov002_022d008c,0xd0)&1) && !((gOv002_Duel_SlotFlags[side&1].cells[index].value>>6)&1)) result=3;
break;
case 0x16fe:
result=self->f8 && !f16 && f15; if(result) {union Event next; next.raw=(u16)(side^diff)|((u16)gOv002_Duel_SlotCounter[side&1].cells[index].value<<16);event=next;}
break;
case 0x183d:
result=self->f8 && normal;
break;
case 0x1841:
if(f21 && kind && side==owner && side==(u8)Ov002_GetLinkedBattleSlot(side,index)) result=1;
break;
case 0x1842:
result=f20 && kind;
break;
case 0x19b0:
result=f20 && !f21 && f22;
break;
case CLOCK_TOWER_PRISON:
result=f15 && kind && gOv002_Duel_SlotCounter[side&1].cells[index].value>=4;
break;
case 0x1aa9:
result=f15 && arg2==id;
break;
case 0x1aad:
case 0x1b2d:
result=f15 && !f16 && diff && side==owner && kind;
break;
case 0x164f:
if(normal && f15 && kind) {i=self->head;while(i) {node=&gOv002_Duel_EffectNodes[i];i=node->next;if(node->id==0x164f) {Ov002_TryTriggerEffect(PACK(owner,type,event.b.kind,id,0x400000),(u16)token,node->value);break;}}}
break;
case 0x1668:
if(normal && f15 && kind) {value=0;i=self->head;while(i) {node=&gOv002_Duel_EffectNodes[i];i=node->next;if(node->id==0x1668) value=node->value|(value<<16);}if(value) Ov002_TryTriggerEffect(PACK(owner,type,event.b.kind,id,0x400000),(u16)token,value);}
break;
case 0x13a1:
if(self->f8 && event.b.kind==13) Ov002_TryTriggerEffect(PACK(owner,type,13,id,0x400000),(u16)token,event.raw);
break;

 }
 if(Ov002_SlotHasEffect(side,index,0x19ae)) result=0;
 if(!f16 && f15 && kind && index<5 && Card_IsMonster(id) && Card_IsArchfiend(id)) {
  for(int slot1=0;slot1<2;slot1++) if(Ov002_IsCardActiveAt(slot1,FIELD_SLOT,0x169f)) {
   rec=SLOT(slot1,10);
   Ov002_TryTriggerEffect(PACK(slot1,type,10,0x169f,(((u32)(owner!=slot1)<<24 & 0x1000000)))|0x200000,TOKEN(rec),event.raw);
  }
 }
 if(f15 && kind && index<5 && Card_IsFusion(id)) {
  if(!f16) for(int slot2=0;slot2<2;slot2++) if(Ov002_IsCardActiveAt(slot2,FIELD_SLOT,0x187f)) {
   rec=SLOT(slot2,10);
   Ov002_TryTriggerEffect(PACK(slot2,type,10,0x187f,(((u32)(owner!=slot2)<<24 & 0x1000000)))|0x200000,TOKEN(rec),event.raw);
  }
  for(j=0;j<2;j++) {i=WORD(data_ov002_022d008c,0xcec)^j;
   for(int slot3=5;slot3<10;slot3++) if(Ov002_IsCardActiveAt(i,slot3,0x1971)) Ov002_TryTriggerEffect(PACK(i,type,slot3,0x1971,0x200000),TOKEN(SLOT(i,slot3)),event.raw);
  }
 }
 if(f16 && kind && Ov002_CountActiveCardsOf(1-side,0x18d1,-1)) Ov002_FindNodeWhereFromSlot(self,func_ov002_021d9688,&event);
 if(f16 && kind && Card_IsRoid(id)) {
  for(int slot4=0;slot4<=4;slot4++) if(Ov002_IsCardActiveAt(side,slot4,0x1a59)) Ov002_TryTriggerEffect(PACK(side,type,slot4,0x1a59,0x200000),TOKEN(SLOT(side,slot4)),event.raw);
 }
 if(f16 && kind) {for(int slot5=0;slot5<=4;slot5++) if(Ov002_IsCardActiveAt(side,slot5,0x1a58)) Ov002_TryTriggerEffect(PACK(side,type,slot5,0x1a58,0x200000),TOKEN(SLOT(side,slot5)),event.raw);}
 if(id==0x18aa && f15 && Ov002_FindInDeckById(side,0x1445)>=0) Ov002_TryTriggerEffect(PACK(side,type,16,0x1445,0x400000),0,event.raw);
 if(Card_GetType(id)==11 && f15 && kind) {
   int slot6;
  for(slot6=gOv002_Duel_GraveCount[side&1].count-1;slot6>=0;slot6--) {
   rec=&gOv002_Duel[side&1].grave[slot6];
   if(rec->id==0x18ec && !rec->disabled) Ov002_TryTriggerEffect(PACK(side,type,14,0x18ec,0x400000),TOKEN(rec),event.raw);
  }
  for(slot6=gOv002_HandCounts[side&1].count-1;slot6>=0;slot6--) {
   rec=&gOv002_Duel[side&1].hand[slot6];
   if(rec->id==0x18ec) Ov002_TryTriggerEffect(PACK(side,type,16,0x18ec,0x400000),TOKEN(rec),event.raw);
  }
 }
 if(f16 && kind && ((self->flags>>25)&1) && Ov002_CountSlotEffects(side,PLAYER_EFFECTS,0x197d)==1) {
  for(int slot8=gOv002_HandCounts[side&1].count-1;slot8>=0;slot8--) {
   rec=&gOv002_Duel[side&1].hand[slot8];
   if(rec->id==0x197d) Ov002_TryTriggerEffect(PACK(side,type,16,0x197d,0x400000),TOKEN(rec),event.raw);
  }
 }
 if(Card_GetType(id)==9 && kind) for(int slot9=0;slot9<=4;slot9++) if(Ov002_IsCardActiveAt(owner,slot9,0x1a8d)) Ov002_QueueSetSlotFlag(owner,slot9,5,1);
 allow=Ov002_IsCardProhibited(id,token)==0;
 if(Ov002_SlotHasEffectValue(WORD(data_ov002_022d008c,0xcec),PLAYER_EFFECTS,0x15ff,token)) allow=0;
 switch(id) {
 case 0x14a5:
  if(allow && kind && !self->rec.disabled) {Ov002_QueueCardActivation(owner,GRAVE,token);
  Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)token);}break;
 case 0x1571:if(!allow) Ov002_AddPlayerEffect(owner,(u16)id,5,(u16)token);break;
 case 0x15bd:if(f16 && f15) Ov002_QueueLoseLifePointsByEffect(self->fc,500,1,0x1595);break;
 case 0x1670:case 0x1671:case 0x1672:if(f15) Ov002_QueueLoseLifePointsByEffect(side,300,0,0x166a);break;
 case 0x16f9:if(allow && kind) Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)token);break;
 case 0x13a6:
  if(allow && normal && f15 && kind && !Ov002_CopyHasEffect(token,self->rec.id)) Ov002_AddPlayerEffect(owner,(u16)self->rec.id,1,(u16)token);break;
 case 0x1466:
  if(allow && side==owner && index<5 && f15 && kind && diff) Ov002_AddPlayerEffect(side,(u16)id,1,(u16)token);break;
 case 0x156b:if(!self->f8) break;
 case 0x1522:
  if(allow && side==owner && index<5 && !f16 && f15 && kind && diff) {
   p=owner==WORD(data_ov002_022d008c,0xcec)?(WORD(data_ov002_022d008c,0xcf8)!=0)*2:1;
   Ov002_AddPlayerEffect(owner,(u16)id,(u16)(((u8)(p&15)<<4)|1),(u16)token);
  }break;
 case 0x17de:
  if(allow && normal && kind && Card_GetType(arg2)==22 && Card_GetIcon(arg2)==4) {
   p=owner==WORD(data_ov002_022d008c,0xcec)?(WORD(data_ov002_022d008c,0xcf8)!=0)*2:1;
   Ov002_AddPlayerEffect(owner,(u16)id,(u16)(((u8)(p&15)<<4)|1),(u16)token);
  }break;
 case 0x185c:
  if(allow && index<5 && !f16 && f15 && kind) {
   p=owner==WORD(data_ov002_022d008c,0xcec)?(WORD(data_ov002_022d008c,0xcf8)!=0)*2:1;
   Ov002_AddPlayerEffect(owner,(u16)id,(u16)(((u8)(p&15)<<4)|1),(u16)token);
  }break;
 case 0x18bc:
  if(allow && normal && event.b.kind==15 && self->f8 && (!f16 || WORD(gOv002_Battle,0x24)!=id)) Ov002_AddPlayerEffect(side,(u16)id,1,(u16)token);break;
 case 0x19f7:case 0x19f8:
  if(allow && f16 && f15 && kind) Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)token);break;
 case 0x1a62:
  if(allow && f15 && kind) Ov002_AddPlayerEffect(owner,(u16)id,(u16)((((u8)((owner==WORD(data_ov002_022d008c,0xcec))+1))<<4)|1),(u16)token);break;
 case 0x1a64:
  if(allow && f16 && f15 && kind) Ov002_AddPlayerEffect(owner,(u16)id,(u16)((((u8)((owner==WORD(data_ov002_022d008c,0xcec))+1))<<4)|1),(u16)token);break;
 case 0x1a9f:
  if(owner==side && index>=5 && !self->f8 && diff && f15 && !f16 && kind) Ov002_AddPlayerEffect(owner,(u16)id,1,(u16)token);break;
 }
 if(normal) {
  if(f15 && attr==17 && Ov002_CountFaceUpCardsOf(side,0x1782)) {
   for(j=5;j<=10;j++) if(Ov002_IsCardActiveAt(side,j,0x1843)) {
    Ov002_QueueAddSlotEffect(side,j,0x1843,2,0);

    /* rec walks the player in 20-byte card steps, so rec+0x38 is cards[i].f8 (face up).
     * Indexing cards[i] or walking a card pointer gives different code. */
    rec = (struct Rec *)&gOv002_Duel[side&1];
    for(i=0;i<=4;rec=(struct Rec *)((char *)rec+20),i++) if(Ov002_GetSlotCardId(side,i)==0x1782 && HALF((char *)rec,0x38) && !(WORD(data_ov002_022d008c,0xd4)&(1<<(i+(side<<4))))) Ov002_QueueAddSlotEffect(side,i,(u16)((u8)side|((u8)j<<8)),8,0);
   }
  }
  if(f15 && self->f8) {if(attr==11) func_ov002_02253a84(0x1862);if(attr==16) func_ov002_02253a10(side,0x1875);}
  if(attr==1 && (flags&0x1000)) Ov002_AddPlayerEffect(side,0x14e2,2,0);
 }
 if(f16 && kind && Card_IsDestinyHero(id)) for(int slot11=0;slot11<=4;slot11++) if(slot11!=index && Ov002_IsCardActiveAt(side,slot11,0x1a03)) {
  p=owner==WORD(data_ov002_022d008c,0xcec)?2:1;
  Ov002_QueueAddSlotEffect(side,slot11,0x1a03,(u16)(((u8)(p&15)<<4)|2),(u16)token);
 }
 if(event.b.kind==11 && index<5 && !Card_IsToken(id)) {
  func_ov002_02253a84(0x142c);
  if(event.b.f17 && Card_IsSpirit(id)) func_ov002_02253a84(0x151a);
  Ov002_AddCountersToActiveCards(0x18b2,1<<(owner*8));
 }
 switch(result) {
 case 1:Ov002_TryTriggerEffect(PACK(owner,type,event.b.kind,id,0x400000),(u16)token,event.raw);return;
 case 2:return;
 case 3:Ov002_TryTriggerEffect(PACK(side,type,index,id,0x200000),(u16)token,event.raw);return;
 }
}

