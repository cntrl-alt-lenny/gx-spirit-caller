#include "../game/ov002_duel.h"

extern int data_ov002_022cd65c[];

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int x);
extern int Card_IsArchfiend(int x);
extern int Card_IsElementalHero(int id);
extern int Card_IsAncientGear(int x);
extern int func_02030584(int arg);
extern int func_020317e4(int x);
extern int Ov002_SlotHasEffectValue(int arg0,int arg1,int arg2,int arg3);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountEnabledCardsWithCounter(int self,int arg1,int arg2);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFaceUpMonstersWhere(int player,int (*fn)(int));
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountTributesForSummon(int self,int id,int check);
extern int Ov002_IsCardProhibited(int a,int b);
extern int func_ov002_021c37e4(int side,int index);
extern int func_ov002_021c9b08(int arg0,int arg1);
extern int func_ov002_021c9bb4(int arg0);
extern int func_ov002_021c9d34(int arg0);
extern int func_ov002_0226e71c(int player,int card);
extern int func_ov002_0226e828(int arg0,int arg1);
extern int func_ov002_0226e8bc(int arg0,int arg1);
extern int func_ov002_0226e90c(int a,int b);
extern int func_ov002_0226e98c(int arg0,int arg1);
extern int func_ov002_0226e9e0(int player,int arg1);
int func_ov002_0226ea6c(int player,int index,int mode,int kind) {
 int id = data_ov002_022cf08c.records[index].id;
 int result=0;
 int a=0x10;
 int b=0x40;
 if (!id) return 0;
 if (!Card_IsMonster(id)) return 0;
 if (Ov002_IsCardProhibited(id,-1)) {
  if (player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=a;
  return 0;
 }
 if (!func_ov002_021c9b08(player,id)) {
  if (player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x17;
  return 0;
 }
 if (!func_02030584(id)) return 0;
 if (Ov002_CountActiveCards(0x135d)) {a=0x50;b=0;}
 if (!func_ov002_021c9d34(player)) {
  a=0;
  if (player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x11;
 }
 if (Ov002_CountEnabledCardsWithCounter(1-player,0x197d,Card_GetAttribute(id))) {
  a=0;
  if (player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x11;
 }
 if (!func_ov002_021c9bb4(player)) b=0;
 switch(id) {
 case 0x1386:case 0x1387:case 0x1388:case 0x1905:
  if(kind) return 0;
  if(!func_ov002_0226e9e0(player,0)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
   return 0;
  }
  if(Ov002_CountTributesForSummon(player,id,1)>=3) {result |= a; result |= b;}
  if(!result) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0;
   return 0;
  }
  return result;
 case 0x16ec:case 0x1725:case 0x1729:case 0x1985:case 0x1986:case 0x1b2e:case 0x1b2f:
  if(func_ov002_0226e71c(player,id)) result|=a|b;
  return result;
 case 0x147b:
  if(!kind && data_ov002_022cf08c.players[player&1].handCount==1) {
   if(Ov002_CountFreeMonsterZones(player) && mode) result|=a;
  }
  break;
 case 0x14db:
  if(Ov002_CountMonsters(player)) a=0;
  break;
 case 0x158b:case 0x160f:
  if(Ov002_CountFaceUpCardsOf(player,id)) a=0;
  break;
 case 0x164a:case 0x164b:case 0x164c:case 0x164d:case 0x164e:case 0x164f:
  if(!Ov002_CountFaceUpCardsOf(player,func_020317e4(id))) a=0;
  break;
 case 0x1691:
  if(!Ov002_CountFaceUpMonstersWhere(player,Card_IsArchfiend)) a=0;
  break;
 case 0x17d8:case 0x1823:a=0;break;
 case 0x1838:
  if(!kind && Ov002_CountFreeMonsterZones(player) && mode) result|=a|b;
  break;
 case 0x1864:
  if(mode && !kind) {
   if(!func_ov002_0226e9e0(player,0)) {
    if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
   } else {
    if(Ov002_CountTributesForSummon(player,id,1)>=1) {result |= a; result |= b;}
    if(!result && player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0;
   }
  }
  break;
 case 0x194c:
  if(data_ov002_022cf08c.players[player&1].handCount<=1) return 0;
  if(!func_ov002_0226e9e0(player,0)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
   return 0;
  }
  if(Ov002_CountTributesForSummon(player,id,1)>=1) result|=a|b;
  return result;
 case 0x1a20:
  if(!kind && Ov002_CountFreeMonsterZones(player) && mode) result|=a;
  break;
 case 0x1a21:
  if(mode && !kind) {
   if(!func_ov002_0226e9e0(player,0)) {
    if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
   } else {
    if(Ov002_CountTributesForSummon(player,id,1)>=1) result|=a;
    if(!result && player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0;
   }
  }
  break;
 case 0x1a96:case 0x1b2d:
  if(!kind && mode && func_ov002_0226e828(player,id)) result|=a;
  break;
 }
 if(!kind && mode) {
  if(Card_IsElementalHero(id) && func_ov002_0226e8bc(player,index)) result|=a;
  if(Card_IsAncientGear(id) && func_ov002_0226e90c(player,index)) result|=a|b;
  if(Card_GetType(id)==9 && func_ov002_0226e98c(player,index)) result|=a;
  if(mode!=2 && Card_IsAncientGear(id) && Ov002_SlotHasEffectValue(player,0xb,0x19ad,index) && Ov002_CountFreeMonsterZones(player)) result|=a;
 }
 if(mode==2) return result;
 switch(func_ov002_021c37e4(player,index)) {
 case 0:case 1:case 2:case 3:case 4:
  if(!kind) {
   if(!Ov002_CountFreeMonsterZones(player)) {
    if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
   } else result|=a|b;
  }
  break;
 case 5:case 6:
  if(kind==1 && Ov002_CountFreeMonsterZones(player)) {result |= a; result |= b;}
  else if(kind) break;
  if(!func_ov002_0226e9e0(player,0)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
  } else {
   if(Ov002_CountTributesForSummon(player,id,1)>=1) result|=a;
   if(Ov002_CountTributesForSummon(player,id,0)>=1) result|=b;
   if(!result && player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0;
  }
  break;
 default:
  if(kind==2 && Ov002_CountFreeMonsterZones(player)) {result |= a; result |= b;}
  else if(kind) break;
  if(!func_ov002_0226e9e0(player,0)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0xb;
  } else {
   if(Ov002_CountTributesForSummon(player,id,1)>=2) result|=a;
   if(Ov002_CountTributesForSummon(player,id,0)>=2) result|=b;
   if(!result && player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0;
  }
  break;
 }
 return result;
}
