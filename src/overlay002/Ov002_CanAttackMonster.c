#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
extern char data_ov002_022cf16c[], data_ov002_022cf1a2[], data_ov002_022cf1a4[], data_ov002_022cf1a8[], data_ov002_022cf1ac[];
extern unsigned int Card_GetType(int id), Card_GetAttribute(int id);
extern int Card_IsToon(int id), Card_IsArchfiend(int id), Card_IsAmazoness(int id),
        func_0202f1d8(int card), Card_IsHarpie(int id), func_0202f59c(int card);
extern int Ov002_GetSlotCardId(int player,int slot), Ov002_GetSpellImmunityMask(int self,int idx),
        Ov002_GetTrapImmunityMask(int self,int idx);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId),
        Ov002_GetSlotEffectValue(int player,int slot,int effectId),
        Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value),
        Ov002_GetSlotLinkKind(int player,int slot,int sourcePlayer,int sourceSlot);
extern int Ov002_CountEffectiveSlotLinksById(int player,int slot,int sourceId),
        Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountFaceUpMonstersLinkedToId(int player,int sourceId),
        Ov002_CountEffectiveLinksFromPlayer(int player,int slot,int sourceId,int sourcePlayer),
        Ov002_IsNormalMonsterInSlot(int,int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int,int,int),
        Ov002_CountFaceUpMonstersOfAttributeExcept(int,int,int),
        Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountEnabledLinksFromPlayer(int player,int slot,int sourceId,int sourcePlayer),
        Ov002_GetSlotAttack(int,int), Ov002_HasFaceUpToon(int player), Ov002_CountMonsters(int),
        Ov002_IsFieldSpell(int);
extern int Ov002_CountMonstersByFaceAndPosition(int side,u16,u16);
struct Slot { unsigned int id:13; unsigned int rest:19; };
#define WORD(p) (*(u32 *)(p))
#define HALF(p) (*(u16 *)(p))
#define ACTIVE(f,h) ((h) & ~(((f)>>6)&1) & ~((((f)>>1)|((f)>>2))&1))
int Ov002_CanAttackMonster(int a,int b,int c,int d,int mode) {
 int id1,id2,m1,m2,off1,idx1,off2,idx2,bit2,bit1;
 int i,count;
 char *p,*scan;
 int j;
 char *q,*base,*row,*half1,*half2;
 int k,l;
 id1=Ov002_GetSlotCardId(a,b);
 id2=Ov002_GetSlotCardId(c,d);
 m1=Ov002_GetSpellImmunityMask(a,b);
 m2=Ov002_GetTrapImmunityMask(a,b);
 if(id2==0) return 0;
 if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x15ff)) {
  if(!Ov002_GetSlotEffectValue(1-a,PLAYER_EFFECTS,0x15ff)) return 0;
  if(Ov002_SlotHasEffectValue(c,d,0x15ff,0)) return 0;
 }
 idx1=b*20; off1=(a&1)*0x868;
 half1=data_ov002_022cf1a4+off1;
 if(ACTIVE(WORD(data_ov002_022cf1ac+off1+idx1),HALF(half1+idx1))) {
  switch(id1) {
  case 0x14fe: return 0;
  case 0x1505: case 0x1644: case 0x1958:
   if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
   if(Ov002_GetSlotLinkKind(c,d,a,b)) return 0;
   break;
  case 0x1a4e:
   if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
   break;
  case 0x1a79:
   if(WORD(data_ov002_022cf1a8+off1+idx1)) {
    if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
    if(Ov002_GetSlotLinkKind(c,d,a,b)) return 0;
   }
   break;
  }
 }
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1561)) return 0;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1852)) return 0;
 if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x1669)) return Ov002_SlotHasEffect(c,d,0x1669);
 bit1=m1&2;
 if(bit1<=0 && Ov002_CountFaceUpMonstersLinkedToId(c,0x1318)>0) return Ov002_CountEnabledSlotLinksById(c,d,0x1318);
 bit2=m2&2;
 if(bit2<=0) {
  count=0; p=data_ov002_022cf16c+(c&1)*0x868+0x30;
  for(i=0;i<=4;i++) {
   if(((struct Slot *)p)->id && Ov002_SlotHasEffect(c,i,0x17fc)) {
    if(i==d) {count=0; break;}
    count++;
   }
   p+=20;
  }
  if(count) return 0;
  if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x17fd)) return 0;
 }
 off2=(c&1)*0x868; row=data_ov002_022cf16c+off2;
 {
  scan=row+0x30;
  for(j=0;j<=4;j++) {
   if(j!=d && ((struct Slot *)scan)->id && Ov002_CountEffectiveLinksFromPlayer(c,j,0x15ea,c)) return 0;
   scan+=20;
  }
 }
 idx2=d*20; half2=data_ov002_022cf1a4+off2;
 if(ACTIVE(WORD(data_ov002_022cf1ac+off2+idx2),HALF(half2+idx2))) {
  switch(id2) {
  case 0x1753:
   if(Ov002_CountFaceUpMonstersOfType(c,13)) return 0;
   break;
  case 0x1744: case 0x1755: case 0x1756: case 0x1863:
   if(Ov002_CountFaceUpMonstersOfTypeExcept(c,Card_GetType(id2),d)) return 0;
   break;
  case 0x179d: {
   base=(char *)((u32)data_ov002_022cf16c+off2); q=base+0x30;
   for(k=0;k<=4;k++) {
    if(((struct Slot *)q)->id && HALF(base+0x38) && Ov002_IsNormalMonsterInSlot(c,k) && Ov002_GetSlotLevel(c,k)<=3) return 0;
    q+=20; base+=20;
   }
   break;
  }
  case 0x1b7e:
   if(Ov002_CountFaceUpMonstersOfAttributeExcept(c,Card_GetAttribute(id2),d)) return 0;
   break;
  }
 }
 if(HALF(half2+idx2)) {
  if(Ov002_GetSlotType(c,d)==10 && Ov002_CountActiveCardsOf(c,0x1703,-1)) return 0;
  if(Card_IsAmazoness(id2) && id2!=0x160f && Ov002_CountActiveCardsOf(c,0x160f,-1)) return 0;
  if(Card_IsArchfiend(id2) && id2!=0x168c && Ov002_CountActiveCardsOf(c,0x168c,-1)) return 0;
  if(func_0202f1d8(id2) && id2!=0x18a0 && Ov002_CountActiveCardsOf(c,0x18a0,-1)) return 0;
  if(Ov002_CountEnabledLinksFromPlayer(c,d,0x1980,1-a) && bit2<=0 && Ov002_GetSlotAttack(a,b)>=0x76c) return 0;
  if(func_0202f59c(id2) && Ov002_CountActiveCardsOf(c,0x1aeb,-1)) return 0;
 }
 if(mode) {
  if(ACTIVE(WORD(data_ov002_022cf1ac+off1+idx1),HALF(half1+idx1))) {
   switch(id1) {
   case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
    if(Ov002_HasFaceUpToon(c)) {
     if(!HALF(half2+idx2) || !Card_IsToon(((struct Slot *)(row+idx2+0x30))->id)) return 0;
    }
    break;
   }
  }
  if(ACTIVE(WORD(data_ov002_022cf1ac+off2+idx2),HALF(half2+idx2))) {
   switch(id2) {
   case 0x1399: if(Ov002_CountMonsters(c)>1) return 0; break;
   case 0x13cd: if(Ov002_IsFieldSpell(0x10f4)) return 0; break;
   case 0x164e: return 0;
   case 0x18b6: if(Ov002_CountMonstersByFaceAndPosition(c,0,1)) return 0; break;
   }
  }
  if(HALF(half2+idx2)) {
   switch(Ov002_GetSlotType(c,d)) {
   case 18: if(Ov002_CountActiveCardsOf(c,0x16ed,d)) return 0; break;
   case 15: if(Ov002_CountActiveCardsOf(c,0x14c6,d)) return 0; break;
   case 19: if(id2!=0x1a2f && Ov002_CountActiveCardsOf(c,0x1a2f,d)) return 0; break;
   }
   if(id2!=0x1a1e && Card_IsHarpie(id2) && Ov002_CountActiveCardsOf(c,0x1a1e,d)) return 0;
   if(id2!=0x1a56 && Ov002_CountActiveCardsOf(c,0x1a56,d)) return 0;
  }
  if(bit1<=0 && Ov002_CountActiveCardsOf(c,0x1777,-1) && Ov002_CountFaceUpCardsOf(c,0x1770)) {
   if(!HALF(half2+idx2)) return 0;
   if(id2!=0x1770) return 0;
  }
  if(Ov002_CountActiveCardsOf(c,0x18b1,-1) && !HALF(half2+idx2) && HALF(data_ov002_022cf1a2+off2+idx2)) return 0;
  {
   for(l=0;l<5;l++) {
    if(l!=d && Ov002_GetSlotCardId(c,l)==0x19a4) {
     u32 f=WORD(row+0x40);
     if(ACTIVE(f,HALF(row+0x38)) && HALF(row+0x36)) return 0;
    }
    row+=20;
   }
  }
  if(bit2<=0 && Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x14d4) && !HALF(half2+idx2)) return 0;
 }
 return 1;
}