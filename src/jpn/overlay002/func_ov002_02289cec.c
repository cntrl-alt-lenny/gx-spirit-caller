#include "../game/ov002_duel.h"

struct F02291248_F2 { u16 bit0:1; u16 pad:5; u16 tag6:6; u16 rest:4; };
struct F02291248_Self { u16 f0; struct F02291248_F2 f2; };
struct State { int side; int target; int pad[5]; int slot; int targetslot; };
extern struct State gOv002_Battle;

extern int Card_GetAttack(int unused0);
extern int Card_IsDestinyHero(int a0);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CountMonstersByPosition(unsigned side, unsigned id);
extern int func_ov002_021be2a4(int a0,int a1,int a2);
extern int Ov002_CountMonstersInGrave(int self);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_GetSlotDefense(int a,int b);
extern int Ov002_GetSlotBaseDefense(int a,int b);
extern int Ov002_EffectFitsSlot(int a0,int a1,int a2);
extern int func_ov002_0227d18c(int id);
extern int func_ov002_02291138(struct F02291248_Self *self, struct F02291248_Self *context);
static inline int positive(int value) { return value < 0 ? 0 : value; }
int func_ov002_02289cec(struct F02291248_Self *self, struct F02291248_Self *context) {
 if (self->f2.tag6==20) {
 unsigned owner=self->f2.bit0;
 int side=gOv002_Battle.side;
 int slot=gOv002_Battle.slot;
 unsigned target=gOv002_Battle.target;
 int targetslot=gOv002_Battle.targetslot;
 int special=targetslot>=5;
 int i;
 int atk=0,def=0;
 switch(self->f0) {
 case 0x12cf: atk=400; def=atk; break;
 case 0x12d0: atk-=400; def=atk; break;
 case 0x12f1: atk=500; break;
 case 0x12f2: def=500; break;
 case 0x1329: atk=700; break;
 case 0x132a: def=700; break;
 case 0x1330: def-=500; break;
 case 0x13ee: atk-=700; break;
 case 0x1492: atk=Ov002_CountMonstersInGrave(owner)*100; break;
 case 0x14eb: atk=-Card_GetAttack(data_ov002_022cf08c.players[target&1].slots[targetslot].card.id)/2; break;
 case 0x14be:
 atk=-data_ov002_022cf08c.players[owner&1].lifePoints;
 if(func_ov002_0227d18c(data_ov002_022cf08c.players[target&1].slots[targetslot].card.id)) return 0;
 if(data_ov002_022cf08c.players[target&1].slots[targetslot].value) {
 if(atk<=-800) atk=-800;
 }
 break;
 case 0x15a6: if(!func_ov002_02291138(self,context)) return 0; atk=500; break;
 case 0x1882: atk=Ov002_CountFaceUpMonstersOfType(owner,11)*200; break;
 case 0x192d: atk=1500; break;
 case 0x16e3: def=data_ov002_022cf08c.players[(1-owner)&1].handCount*200; atk=def; break;
 case 0x1763: def-=4000; break;
 case 0x1514: atk=500; break;
 case 0x153d: atk=200; def=500; break;
 case 0x1409:
 if(side!=target) {
 if(side==owner) {
 int count=0;
 if(!data_ov002_022cf08c.players[side&1].slots[slot].value && Ov002_EffectFitsSlot((int)self,side,slot)) {
 for(i=0;i<=4;i++) {
 if(Ov002_EffectFitsSlot((int)self,owner,i) && !data_ov002_022cf08c.players[owner&1].slots[i].value)
 count+=1+(data_ov002_022cf08c.players[owner&1].slots[i].card.id==0x18fc);
 }
 if(Ov002_CountMonstersByPosition(1-owner,1)+1<count) return 1;
 }
 } else {
 if(!data_ov002_022cf08c.players[target&1].slots[targetslot].value && Ov002_EffectFitsSlot((int)self,side,slot)) {
 int a=Ov002_GetSlotAttack(target,targetslot);
 int b=Ov002_GetSlotAttack(side,slot);
 if(a*2-b>=data_ov002_022cf08c.players[(1-owner)&1].lifePoints) return 1;
 }
 }
 }
 break;
 case 0x167b:
 for(i=0;i<=4;i++) {
 if(i!=targetslot && data_ov002_022cf08c.players[owner&1].slots[i].active) def+=Ov002_GetSlotBaseDefense(owner,i);
 }
 break;
 case 0x1853:
 for(i=0;i<=4;i++) {
 if(Ov002_EffectFitsSlot((int)self,owner,i)) {
 int a=Ov002_GetSlotAttack(owner,i);
 atk=a>atk?a:atk;
 }
 }
 break;
 case 0x1a60:
 if(owner==target) {
 if(Card_IsDestinyHero(Ov002_GetSlotCardId(target,targetslot))) atk=800;
 }
 if(owner!=target) {
 if(Card_IsDestinyHero(Ov002_GetSlotCardId(side,slot))) atk=800;
 }
 break;
 case 0x1a69: atk=500; break;
 }
 if(special) {
 int count=0;
 for(i=0;i<=4;i++) count+=func_ov002_021be2a4(side,i,1);
 if(count>1) {
 switch(self->f0) {
 case 0x12cf: return side==self->f2.bit0;
 case 0x12d0: return target==self->f2.bit0;
 }
 }
 if(owner==side && atk!=0) {
 int a=Ov002_GetSlotAttack(side,slot);
 if(atk+a>=data_ov002_022cf08c.players[(1-owner)&1].lifePoints) return 1;
 }
 } else {
 if(side!=target && (atk|def)) {
 if(owner==target) {
 int state=data_ov002_022cf08c.players[owner&1].slots[targetslot].value;
 int a=Ov002_GetSlotAttack((1-owner),slot);
 int b;
 int change;
 if(state) b=Ov002_GetSlotDefense(owner,targetslot);
 else b=Ov002_GetSlotAttack(owner,targetslot);
 if(state) {
 change=positive(-atk)+positive(def);
 } else {
 change=positive(-atk)+positive(atk);
 }
 int total=b+change;
 if(a<=total) {
 int damage=total-a;
 if(a>b) return 1;
 switch(Ov002_GetSlotCardId(owner,targetslot)) {
 case 0x1292: return 1;
 }
 if(damage>=data_ov002_022cf08c.players[(1-owner)&1].lifePoints) return 1;
 }
 } else {
 int state=data_ov002_022cf08c.players[(1-owner)&1].slots[targetslot].value;
 int a=Ov002_GetSlotAttack(owner,slot);
 int b;
 int change;
 if(state) b=Ov002_GetSlotDefense((1-owner),targetslot);
 else b=Ov002_GetSlotAttack((1-owner),targetslot);
 if(state) change=positive(atk)+positive(-def);
 else change=positive(atk)+positive(-atk);
 if(a<=b && a+change>b) return 1;
 if(!state) {
 int life=data_ov002_022cf08c.players[(1-owner)&1].lifePoints;
 if(a-b<life && a+change-b>=life) return 1;
 }
 }
 return 0;
 }
 }
 }
 return 0;
}
