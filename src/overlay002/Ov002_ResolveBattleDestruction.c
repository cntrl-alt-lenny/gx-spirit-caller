typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct S { int side,slot,mode,index,id,f14,f18,attack,defense,f24,f28,special,disabled,f34; } S;
typedef struct { u32 id:13,side:1,unused:8,index:8,rest:2; u32 tail[4]; } Obj;
struct Card { unsigned id:13,side:1,gap:8,index:8,rest:2; u32 f4; u16 active,link; u32 fc,flags; };
struct Player { char pad[48]; struct Card cards[10]; char tail[1904]; };
struct Globals { int f0,other,busy; char pad[16]; int slot,otherSlot,damage; char gap[156]; struct Card a; struct Card b; };
struct State { char pad[0xcec]; int side; char gap[64]; int step; };
struct Request { u16 id; u16 side:1,rest:15; int fields[5]; };
struct Node { u16 pair; u16 kind:4,rest:12; u16 pad,next; };
struct Event { unsigned low:9,side:1,index:4,mode:1,flagA:1,flagB:1,set:1,other:1,type:4,rest:9; };
extern S gOv002_BattleSides[];
extern struct Globals gOv002_Battle;
extern Obj gOv002_SavedBattleSlots, gOv002_SavedTargetSlot;
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[],data_ov002_022cf1a6[];
extern struct State data_ov002_022d016c;
extern struct Node data_ov002_022d0650[];
extern int Card_IsMonster(int);
extern int Card_IsToken(int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int func_ov002_021b3f0c(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern int Ov002_GetSlotCounterBelowLimit(int,int);
extern int func_ov002_021badb0(S *);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_IsCardProhibited(int,int);
extern int Ov002_GoesToGrave(int);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d9144(int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern void Ov002_SendBattleDestroyedMonster(Obj *,u32);
typedef struct Request Card021c1e44;
extern int Ov002_QueueDestroyCardInBattleBuffer(Card021c1e44 *,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueShowCardEffect(int,int);
/* The definition types the first parameter void *; this caller passes a player number. */
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void Ov002_QueueDeckShuffle(int);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int func_ov002_021e30b4(int,int,int);
extern int func_ov002_022550b8(int);
#define ACTIVE(c) (((c).active & ~(((c).flags>>6)&1)) & ~((((c).flags>>1)|((c).flags>>2))&1))
#define CODE(w) ((w).index*2+(w).side)
#define HALF(sym,off,i) (*(u16 *)((sym)+(off)+(i)*20))
int Ov002_ResolveBattleDestruction(int side) {
 int mask,i;
 int other=gOv002_Battle.other;
 S *a;
 S *b;
 Obj *oa,*ob;
 int aliveA,aliveB,activeA,activeB;
 int offsetA,offsetB;
 int inverse=1-side;
 a=&gOv002_BattleSides[side];
 b=&gOv002_BattleSides[inverse];
 switch(a->special) {
 default: oa=&gOv002_SavedBattleSlots; break;
 case 0: oa=(Obj *)&data_ov002_022cf16c[side&1].cards[a->slot]; break;
 }
 if(b->special) ob=&gOv002_SavedTargetSlot;
 else ob=(Obj *)&data_ov002_022cf16c[other&1].cards[b->slot];
 aliveA=0;
 if(!a->disabled && a->special && gOv002_Battle.a.id) aliveA=1;
 aliveB=0;
 if(!b->disabled && b->special && gOv002_Battle.b.id) aliveB=1;
 activeA=0;
 offsetA=(side&1)*0x868;
 if(a->index==CODE(data_ov002_022cf16c[side&1].cards[a->slot])) {if(HALF(data_ov002_022cf1a4,offsetA,a->slot)!=0) activeA=1;}
 activeB=0;
 offsetB=(other&1)*0x868;
 if(b->index==CODE(data_ov002_022cf16c[other&1].cards[b->slot])) {if(HALF(data_ov002_022cf1a4,offsetB,b->slot)!=0) activeB=1;}
 if(gOv002_Battle.busy) return 1;
 switch(data_ov002_022d016c.step) {
 case 0:
 if(func_ov002_021badb0(a)) {
 switch(a->id) {
 case 0x13a4: if(func_ov002_022550b8(side)) a->disabled=1; break;
 case 0x147a: if(!Ov002_CountFaceUpCardsOf(side,0x146f)) a->disabled=1; break;
 } }
 if(func_ov002_021badb0(b)) {
 switch(b->id) {
 case 0x13a4: if(func_ov002_022550b8(other)) b->disabled=1; break;
 case 0x147a: if(!Ov002_CountFaceUpCardsOf(other,0x146f)) b->disabled=1; break;
 } }
 data_ov002_022d016c.step++; return 0;
 case 1:
 if(aliveA && !Ov002_IsCardProhibited(a->id,a->index)&& !Ov002_SlotHasEffectValue(data_ov002_022d016c.side,11,0x15ff,a->index)) {
 switch(a->id) {
 case 0x1836: Ov002_AddPlayerEffect(side,(u16)a->id,1,(u16)a->index); break;
 }
 }
 if(aliveA) {
 switch(b->id) {
 case 0x12a0: if(activeB) Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,(u16)b->id,1,0); break;
 case 0x12a6: if(activeB && Card_IsMonster(a->id)) Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,0x12a6,2,(u16)(other+a->index*2)); break;
 case 0x1415: if(func_ov002_021badb0(b)) Ov002_AddPlayerEffect(other,0x1415,1,(u16)(oa->index*2+oa->side)); break;
 case 0x147d: if(activeB && func_ov002_021badb0(b)) { Ov002_QueueCardActivation(other,gOv002_Battle.otherSlot,b->index); Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,(u16)b->id,3,0); } break;
 case 0x1529: if(Ov002_GetSlotCounterBelowLimit(other,gOv002_Battle.otherSlot)<2) {Ov002_QueueCardActivation(other,gOv002_Battle.otherSlot,b->index); func_ov002_021d9144(other,gOv002_Battle.otherSlot,1);} break;
 case 0x17d2: case 0x17d3: case 0x17d7: case 0x17d8: case 0x17da: if(activeB) Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,0x17d2,2,0); break;
 case 0x1adc: if(activeB) Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,0x17d2,(u16)(((u8)((data_ov002_022d016c.side==other)+1)<<4)|2),0); break;
 case 0x1add: if(activeB && a->f34) Ov002_QueueAddSlotEffect(other,gOv002_Battle.otherSlot,0x17d2,(u16)(((u8)((data_ov002_022d016c.side==other)+1)<<4)|2),0); break;
 } }
 if(aliveB && !Ov002_IsCardProhibited(b->id,b->index) && !Ov002_SlotHasEffectValue(data_ov002_022d016c.side,11,0x15ff,b->index)) {
 switch(b->id) {
 case 0x1836: if(!gOv002_Battle.damage) Ov002_AddPlayerEffect(other,(u16)b->id,1,(u16)b->index); break;
 }
 }
 if(aliveB) {
 switch(a->id) {
 case 0x12a0: if(activeA) Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,(u16)a->id,1,0); break;
 case 0x12a6: if(activeA && Card_IsMonster(b->id)) Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,0x12a6,2,(u16)(side+b->index*2)); break;
 case 0x1415: if(func_ov002_021badb0(a)) Ov002_AddPlayerEffect(side,0x1415,1,(u16)(ob->index*2+ob->side)); break;
 case 0x147d: if(activeA && func_ov002_021badb0(a)) { Ov002_QueueCardActivation(side,gOv002_Battle.slot,a->index); Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,(u16)a->id,3,0); } break;
 case 0x1529: if(Ov002_GetSlotCounterBelowLimit(side,gOv002_Battle.slot)<2) {Ov002_QueueCardActivation(side,gOv002_Battle.slot,a->index); func_ov002_021d9144(side,gOv002_Battle.slot,1);} break;
 case 0x17d2: case 0x17d3: case 0x17d7: case 0x17d8: case 0x17da: if(activeA) Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,0x17d2,2,0); break;
 case 0x1adc: if(activeA) Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,0x17d2,(u16)(((u8)((data_ov002_022d016c.side==side)+1)<<4)|2),0); break;
 case 0x1add: if(activeA && b->f34) Ov002_QueueAddSlotEffect(side,gOv002_Battle.slot,0x17d2,(u16)(((u8)((data_ov002_022d016c.side==side)+1)<<4)|2),0); break;
 } }
 data_ov002_022d016c.step++; return 0;
 case 2: {
 func_ov002_021e2b3c();
 mask=0;
 if(a->disabled) {
 if(a->special) {struct Request req = {0}; req.side=(u16)side; Ov002_QueueDestroyCardInBattleBuffer(&req,0);}
 else Ov002_DestroySlotByCardId(side,a->slot,0,0);
 } else if(aliveA) {
 struct Event event = {0}; int notify;
 event.low=a->index; event.other=other; event.side=side; event.index=a->slot; event.set=1;event.mode=a->mode;event.flagA=1;event.flagB=1;event.type=14;
 if(Card_IsToken(a->id) || (a->id==0x16f8 && func_ov002_021badb0(a)) || !Ov002_GoesToGrave(a->index)) event.type=15;
 if(func_ov002_021badb0(b)) {switch(b->id) {
 case 0x16f8: event.type=15;break;
 case 0x147a:case 0x14b7:if(activeB) event.type=15;break;
 case 0x15d9:case 0x18e6:if(Ov002_SlotHasEffectValue(other,11,b->id,b->index))event.type=15;break;
 case 0x1ade:if(activeB && Ov002_SlotHasEffect(other,gOv002_Battle.otherSlot,b->id))event.type=15;break;
 } }
 if(!Card_IsToken(a->id) && Ov002_CountActiveCards(0x1797)) {event.type=13;mask|=1<<(event.low&1);}
 Ov002_SendBattleDestroyedMonster(oa,*(u32 *)&event);
 notify=0;
 switch(b->id) {
 case 0x147a:
 case 0x1520:
 case 0x1592:
 case 0x158f:
 case 0x164d:
 case 0x16c5:
 case 0x1704:
 case 0x170b:
 case 0x172a:
 case 0x172b:
 case 0x174a:
 case 0x174b:
 case 0x1791:
 case 0x1792:
 case 0x18ae:
 case 0x18c8:
 case 0x193b:
 case 0x1943:
 case 0x194f:
 case 0x1987:
 case 0x19a4:
 case 0x19d3:
 case 0x1a23:
 notify=activeB;break;
 case 0x15dc:
 case 0x16c6:
 case 0x17c7:
 case 0x17c8:
 case 0x1a1c:
 case 0x1aad:
 case 0x1ab0:
 case 0x1b2d:
 case 0x1b7f:
 notify=1;break;
 case 0x1a95:if(activeB && event.type==14 && func_ov002_021badb0(b) && func_ov002_021b3f0c(side,a->slot,0x1a90)) Ov002_QueueAddSlotEffect(other,b->slot,(u16)b->id,2,(u16)a->index);break;
 }
 if(notify) func_ov002_021e30b4((((u32)b->side<<31)&0x80000000)|0x2c200000|((b->slot<<16)&0x1f0000)|(u16)b->id,(u16)b->index,*(u32 *)&event);
 if(activeB) {
 u16 link=HALF(data_ov002_022cf1a6,offsetB,gOv002_Battle.otherSlot);
 if(link) {do {
 struct Node *node=&data_ov002_022d0650[link];
 int kind=node->kind;
 link=node->next;
 switch(kind) { case 10: case 11: {
 int player=(u8)node->pair;
 int index=(u8)(node->pair>>8);
 int id=data_ov002_022cf16c[player&1].cards[index].id;
 struct Player *p=&data_ov002_022cf16c[player&1];
 if(ACTIVE(p->cards[index])) {
 int use=0;
 switch(id) {
 case 0x15d1: use=(side!=player && !Ov002_SlotHasEffect(player,index,0x15b3));break;
 case 0x15d5: use=(kind==11 && !Ov002_SlotHasEffect(player,index,0x15b3));break;
 case 0x18d0:case 0x1a69:use=(side!=player && event.type==14);break;
 case 0x197c:use=1;break;
 }
 if(use) {
 func_ov002_021e30b4((((u32)player<<31)&0x80000000)|0x2c200000|((index<<16)&0x1f0000)|(u16)p->cards[index].id,(u16)CODE(p->cards[index]),*(u32 *)&event);
 }
 } } } } while(link); } }
 }
 if(b->disabled) {
 if(b->special) {struct Request req = {0}; req.side=(u16)other; Ov002_QueueDestroyCardInBattleBuffer(&req,1);}
 else Ov002_DestroySlotByCardId(other,b->slot,0,0);
 } else if(aliveB) {
 struct Event event = {0}; int notify;
 event.low=b->index; event.other=side; event.side=other; event.index=b->slot; event.set=1;event.mode=b->mode;event.flagA=1;event.flagB=1;event.type=14;
 if(Card_IsToken(b->id) || (b->id==0x16f8 && func_ov002_021badb0(b)) || !Ov002_GoesToGrave(b->index)) event.type=15;
 if(func_ov002_021badb0(a)) {switch(a->id) {
 case 0x16f8: event.type=15;break;
 case 0x147a:case 0x14b7:if(activeA) event.type=15;break;
 case 0x15d9:case 0x18e6:if(Ov002_SlotHasEffectValue(side,11,a->id,a->index))event.type=15;break;
 case 0x1ade:if(activeA && Ov002_SlotHasEffect(side,gOv002_Battle.slot,a->id))event.type=15;break;
 } }
 if(!Card_IsToken(b->id) && Ov002_CountActiveCards(0x1797)) {event.type=13;mask|=1<<(event.low&1);}
 notify=0;
 switch(a->id) {
 case 0x147a:
 case 0x1520:
 case 0x1592:
 case 0x158f:
 case 0x1641:
 case 0x164d:
 case 0x16c5:
 case 0x1704:
 case 0x170b:
 case 0x172a:
 case 0x172b:
 case 0x174a:
 case 0x174b:
 case 0x178d:
 case 0x1791:
 case 0x1792:
 case 0x18ae:
 case 0x18c8:
 case 0x193b:
 case 0x1943:
 case 0x194f:
 case 0x1987:
 case 0x19a4:
 case 0x19d3:
 case 0x1a23:
 notify=activeA;break;
 case 0x15dc:
 case 0x16c6:
 case 0x17c7:
 case 0x17c8:
 case 0x1a1c:
 case 0x1aad:
 case 0x1ab0:
 case 0x1b2d:
 case 0x1b7f:
 notify=1;break;
 case 0x1a95:if(activeA && event.type==14 && func_ov002_021badb0(a) && func_ov002_021b3f0c(other,b->slot,0x1a90)) Ov002_QueueAddSlotEffect(side,a->slot,(u16)a->id,2,(u16)b->index);break;
 }
 if(notify) func_ov002_021e30b4((((u32)a->side<<31)&0x80000000)|0x2c200000|((a->slot<<16)&0x1f0000)|(u16)a->id,(u16)a->index,*(u32 *)&event);
 if(activeA) {
 u16 link=HALF(data_ov002_022cf1a6,offsetA,gOv002_Battle.slot);
 if(link) {do {
 struct Node *node=&data_ov002_022d0650[link];
 int kind=node->kind;
 link=node->next;
 switch(kind) { case 10: case 11: {
 u8 player=(u8)node->pair;
 u8 index=(u8)(node->pair>>8);
 struct Card *card=(struct Card *)((char *)(&data_ov002_022cf16c[player&1])+index*20+0x30);
 int id=card->id;
 if(card->active & ~((card->flags>>6)&1) & ~(((card->flags>>1)|(card->flags>>2))&1)) {
 int use=0;
 switch(id) {
 case 0x15d1: use=(other!=player && !Ov002_SlotHasEffect(player,index,0x15b3));break;
 case 0x15d5: use=(kind==11 && !Ov002_SlotHasEffect(player,index,0x15b3));break;
 case 0x18d0:case 0x1a69:use=(other!=player && event.type==14);break;
 case 0x197c:use=1;break;
 case 0x19d8: if(b->f28>=5)Ov002_QueueAddSlotEffect(player,index,(u16)id,1,0);break;
 }
 if(use) {
 card=(struct Card *)((char *)data_ov002_022cf16c[player&1].cards+index*20);
 func_ov002_021e30b4((((u32)player<<31)&0x80000000)|0x2c200000|((index<<16)&0x1f0000)|(u16)card->id,(u16)(card->index*2+card->side),*(u32 *)&event);
 }
 } } } } while(link); } }
 Ov002_SendBattleDestroyedMonster(ob,*(u32 *)&event);
 }
 {for(i=0;i<2;i++) {int player=data_ov002_022d016c.side^i; int j; struct Card *card=&data_ov002_022cf16c[player&1].cards[5];for(j=5;j<10;card++,j++) if(card->id && Ov002_SlotHasEffect(player,j,0x15b3))Ov002_DestroySlotByCardId(player,j,0,card->id);}}
 if(activeA && a->attack<b->defense && b->mode && func_ov002_021badb0(b)) {
 int yes=0;
 switch(b->id) {case 0x152c:yes=gOv002_Battle.damage>0;break;case 0x1658:case 0x1751:yes=side!=other;break;case 0x16b7:yes=1;break;}
 if(yes) {Ov002_QueueCardActivation(other,gOv002_Battle.otherSlot,b->index);Ov002_DestroySlotByCardId(side,gOv002_Battle.slot,1,b->id);}
 }
 if(activeA && Ov002_SlotHasEffect(side,gOv002_Battle.slot,0x1493)) {Ov002_QueueShowCardEffect(inverse,0x1493);Ov002_DestroySlotByCardId(side,gOv002_Battle.slot,1,0x1493);}
 if(activeA && Ov002_SlotHasEffect(side,gOv002_Battle.slot,0x162e)) {Ov002_QueueShowCardEffect(inverse,0x162e);Ov002_DestroySlotByCardId(side,gOv002_Battle.slot,1,0x162e);}
 if(activeA && Ov002_SlotHasEffect(side,gOv002_Battle.slot,0x1883)) {Ov002_QueueShowCardEffect(inverse,0x1883);Ov002_DestroySlotByCardId(side,gOv002_Battle.slot,1,0x1883);}
 if(Ov002_SlotHasEffect(other,gOv002_Battle.otherSlot,0x1140) && activeB) {Ov002_QueueCardActivation(side,gOv002_Battle.slot,a->index);Ov002_DestroySlotByCardId(other,gOv002_Battle.otherSlot,1,a->id);}
 if(mask) {if(mask&(1<<side))Ov002_QueueDeckShuffle(side);if(mask&(1<<other))Ov002_QueueDeckShuffle(other);}
 func_ov002_021e2c5c();data_ov002_022d016c.step++;return 0;
 }
 }
 return 1;
}
