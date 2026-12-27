#include "game/ov002_areas.h"

typedef unsigned int u32;
extern char data_ov002_022cd73c[], data_ov002_022d016c[];
extern char data_ov002_022cf16c[], data_ov002_022cf178[], data_ov002_022cf17c[], data_ov002_022cf1a8[], data_ov002_022cf1ac[], data_ov002_022cf270[];
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_IsSlotProhibited(int,int);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern void Ov002_ComputeCardStats(int player,int slot,int*ctx);
extern int Ov002_GetSpellImmunityMask(int self,int idx);
extern int Ov002_GetTrapImmunityMask(int self,int idx);
extern int Ov002_CountEffectiveSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSpellTrapsCounterAtLeast(int,int,int);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player,int target);
extern int Ov002_CountActiveCardsExceptSides(int,int,int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotEffectValue(int player,int slot,int effectId);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_SlotHasEffectKind(int player,int slot,int effectId,int kind);
extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_HasDirectAttackBlocker(int);
extern int Ov002_PassesDirectAttackRestrictions(int player,int slot);
extern int Ov002_CountEnabledCardsWithCounter(int self,int,int);
extern int Ov002_SlotHasCurrentTurnEffect(int player,int slot,int effectId);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int,int,int);
extern int Ov002_CountTributableMonstersExcept(int self,int excludeKey);
struct Slot { unsigned id:13; unsigned bit13:1; unsigned rest:8; unsigned kind:8; unsigned tail:2; };
#define FLAGS (*(u32 *)(flags + idx))
#define BLOCKED (((FLAGS >> 16)&1) || ((FLAGS >> 17)&1) || ((FLAGS >> 18)&1))
#define FAIL { goto cannot_use; }
int Ov002_PassesAttackRestrictions(int a,int b,int mode) {
 int id,off,idx,face,kind,level,attack,m1,m2,other,b1,b2,c2;
 char *flags;
 int card[11];
 id=Ov002_GetSlotCardId(a,b);
 idx=b*20; off=(a&1)*0x868;
 flags=data_ov002_022cf1ac+off;
 face=!((FLAGS>>6)&1);
 if ((FLAGS>>24)&1) FAIL;
 if (Ov002_IsSlotProhibited(a,b)) {
  if (a==*(int *)(data_ov002_022cd73c+4)) *(int *)(data_ov002_022d016c+0xd80)=0x10;
  return 0;
 }
 if (Ov002_CountActiveCardsOf(a,0x1a79,-1)) {
  if(id!=0x1a79 || *(int *)(data_ov002_022cf1a8+off+idx)==0) {
   int i; char *p=data_ov002_022cf16c+off;
   for(i=0;i<=4;i++,p+=20) {
    if(i!=b && Ov002_GetSlotCardId(a,i)==0x1a79 && *(int *)(p+0x3c)!=0) FAIL;
   }
  }
 }
 Ov002_ComputeCardStats(a,b,card);
 kind=card[1]; level=card[4]; attack=card[5];
 m1=Ov002_GetSpellImmunityMask(a,b); m2=Ov002_GetTrapImmunityMask(a,b);
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x149d)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x13f3)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1842)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1103)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1243)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x14b2)) FAIL;
 c2=m2&2;
 if(c2<=0 && Ov002_CountEnabledSpellTrapsCounterAtLeast(1-a,0x1766,attack)) FAIL;
 b1=m1&1;
 if(b1<=0 && Ov002_CountSpellTrapsBelowCounterLimit(a,0x1400)) FAIL;
 b2=m1&2;
 if(b2<=0 && Ov002_CountSpellTrapsBelowCounterLimit(1-a,0x1400)) FAIL;
 if(Ov002_CountActiveCardsExceptSides(0x14a1,a,m1) && BLOCKED) FAIL;
 if(level>=4 && Ov002_CountActiveCardsExceptSides(0x140e,a,m2)) FAIL;
 if(Ov002_CountActiveCards(0x1469)) {
  int v=Ov002_GetSlotEffectValue(a,PLAYER_EFFECTS,0x1469);
  if(v>=0 && v!=((struct Slot *)(data_ov002_022cf16c+off+0x30+idx))->kind*2+((struct Slot *)(data_ov002_022cf16c+off+0x30+idx))->bit13) FAIL;
 }
 if(Ov002_CountEnabledSlotLinksById(a,b,0x1280)) FAIL;
 if(Ov002_CountEnabledSlotLinksById(a,b,0x128a)) FAIL;
 if(Ov002_CountEnabledSlotLinksById(a,b,0x1743)) FAIL;
 if(Ov002_CountActiveCards(0x1284)-(id==0x1284)>0) FAIL;
 other=1-a;
 if(Ov002_CountActiveCardsOf(other,0x1865,-1) && BLOCKED) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1944)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1208)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x15ed)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x156a)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1900)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x14f7)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1a7b)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1af4)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1af5)) FAIL;
 if(Ov002_SlotHasEffectValue(a,b,0x1819,0)) FAIL;
 if(Ov002_SlotHasEffectValue(a,b,0x1890,1)) FAIL;
 if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x15ff) && !Ov002_SlotHasEffect(a,b,0x15ff)) FAIL;
 if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x195b)) {
  struct Slot *slot=(struct Slot *)(data_ov002_022cf16c+off+0x30);
  if(((struct Slot *)((char *)slot+idx))->kind*2+((struct Slot *)((char *)slot+
          idx))->bit13!=Ov002_GetSlotEffectValue(a,PLAYER_EFFECTS,0x195b)) FAIL;
 }
 if(Ov002_SlotHasEffectKind(a,PLAYER_EFFECTS,0x1a02,2)) FAIL;
 if(b1<=0 && Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x1a0d)) FAIL;
 switch(id) {
 case 0xfa6: case 0xfa7:
  if(!Ov002_SlotHasEffect(a,b,0x175b) && Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x175b)) FAIL;
  if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x15e0) == 0) break;
  FAIL;
 case 0xff8:
  if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x17f6) == 0) break;
  FAIL;
 case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x1563: case 0x1564: case 0x1565: case 0x1566:
  if(face && BLOCKED) FAIL;
  break;
 case 0x1622:
  if(face) {
   if(Ov002_CountFieldCardsIncludingBattle(a)>1) FAIL;
   if(*(int *)(data_ov002_022cf178+off) == 0) break;
   FAIL;
  }
  break;
 case 0x1636: case 0x1639:
  if(id==((struct Slot *)(data_ov002_022cf16c+off+0x30+idx))->id) FAIL;
  break;
 case 0x16c9: case 0x16cb: case 0x19c8:
  if(Ov002_SlotHasEffect(a,b,0xfb6) == 0) break;
  FAIL;
 case 0x161b:
  if(face && BLOCKED) FAIL;
  break;
 case 0x17c7: case 0x17c8:
  if(face && (((FLAGS>>16)&1) || ((FLAGS>>18)&1))) FAIL;
  break;
 }
 if(!Ov002_HasDirectAttackBlocker(other) && !Ov002_PassesDirectAttackRestrictions(a,b)) FAIL;
 if(mode) {
  if(b2<=0 && Ov002_CountSpellTrapsBelowCounterLimit(other,0x1102)) FAIL;
  if(kind!=7 && Ov002_CountEffectiveSlotLinksById(a,b,0x130e)) FAIL;
  if(attack>=0x5dc && Ov002_CountActiveCardsExceptSides(0x134a,a,m1)) FAIL;
  if(kind==10 && b2<=0 && Ov002_CountActiveCardsOf(other,0x12e0,-1)) FAIL;
  if(Ov002_SlotHasEffect(a,b,0x12d1)) FAIL;
  if(Ov002_CountActiveCardsExceptSides(0x14d1,a,m1) && BLOCKED) {
   if(kind==*(int *)(data_ov002_022cf270+off)) FAIL;
   if(kind==*(int *)(data_ov002_022cf270+(other&1)*0x868)) FAIL;
  }
  if((m2&1)<=0 && Ov002_CountEnabledCardsWithCounter(a,0x1358,kind)) FAIL;
  if(c2<=0 && Ov002_CountEnabledCardsWithCounter(other,0x1358,kind)) FAIL;
  if(c2<=0 && Ov002_CountActiveCardsOf(other,0x1a19,-1)) {
   int i;
   for(i=1;i<=6;i++) {
    if((card[3]&(1<<i)) && Ov002_CountEnabledCardsWithCounter(other,0x1a19,i)) FAIL;
   }
  }
  if(attack>=0x76c && Ov002_CountActiveCards(0x1523)) FAIL;
  if(Ov002_SlotHasEffect(a,b,0x182c)) FAIL;
  if(Ov002_SlotHasEffect(a,PLAYER_EFFECTS,0x1886)) FAIL;
  if(Ov002_SlotHasCurrentTurnEffect(a,PLAYER_EFFECTS,0x172d)) FAIL;
  switch(id) {
  case 0x1441: if(face == 0) break; FAIL;
  case 0x14db: if(!face) break; if(Ov002_CountFaceUpMonstersOfTypeExcept(a,1,b) != 0) break; FAIL;
  case 0x1813: case 0x1815: case 0x195a: FAIL;
  case 0x1aa0: if(Ov002_SlotHasEffect(a,b,0xfb6) != 0) FAIL; break;
  }
 }
 if(mode) {
  int cost=0;
  if(face) {
   switch(id) {
   case 0x11cd: case 0x18a4: cost=1000; break;
   case 0x127d: case 0x127e: case 0x127f: case 0x12a5: cost=500; break;
   case 0x128f: case 0x12a0:
    if(!Ov002_CountTributableMonstersExcept(a,(unsigned short)((unsigned char)a|((unsigned char)b<<8)))) return 0;
    break;
   }
  }
  if(b2<=0) {
   int count=Ov002_CountActiveCardsOf(other,0x131d,-1);
   if(*(u32 *)(data_ov002_022cf17c+off)<count) FAIL;
  }
  {
   int v=Ov002_CountActiveCardsExceptSides(0x1320,a,m1);
   int threshold=v*500+cost;
   if(*(int *)(data_ov002_022cf16c+off)<=threshold) FAIL;
  }
 }
 return 1;
cannot_use:
 if (a == *(int *)(data_ov002_022cd73c+4)) *(int *)(data_ov002_022d016c+0xd80)=0x13;
 return 0;
}







