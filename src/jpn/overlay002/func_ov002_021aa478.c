#include "../game/ov002_duel.h"

struct Stats { int id, type, f8, flags, attr, atk, def, baseatk, basedef, f24, f28; };
struct Summary { int player, slot, mode, packed, id, f14, f18, f1c, f20, type, attr, f2c, f30, f34; };
struct State { int player, other, direct, f0c, f10, f14, f18, slot, otherslot; int pad24[2]; struct Summary result[2]; struct { int value; int pad[4]; } status[2]; };
extern struct State gOv002_Battle;
extern struct Summary gOv002_BattleSides[];
extern char data_ov002_022cd444[];
extern int data_ov002_022cd65c[];

extern int Card_IsElementalHero(int);
extern int Card_IsDestinyHero(int);
extern int func_0202f418(int);
extern void func_ov002_021aa3c0(unsigned,int,int,int);
extern void func_ov002_021b0afc(void *,int);
extern int func_ov002_021b2f34(int,int,int);
extern int func_ov002_021b2fcc(int,int,int);
extern int func_ov002_021b306c(int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern int func_ov002_021b4190(int,int,int);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_GetSlotCardIdBeforeAliases(int,int);
extern int Ov002_IsCardActiveAt(int,int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountActiveCardsExceptSides(int,int,int);
extern int Ov002_CountMonsters(int);
extern int Ov002_GetSpellImmunityMask(int,int);
extern int func_ov002_021c2488(void);
extern int Ov002_CountInHandByType(int,int);
extern void Ov002_ComputeCardStats(int,int,struct Stats *);
extern void Ov002_QueueCardActivation(int,int,int);
extern int Ov002_GetBattleStatModifier(int,int);
struct Pair { int attacker, defender; };
void func_ov002_021aa478(int apply,int cached) {
 struct Stats stats[2];
 int b;
 int a=gOv002_Battle.player;
 struct Summary *mine=&gOv002_BattleSides[a];
 struct Summary *other=&gOv002_BattleSides[1-a];
 b=gOv002_Battle.other;
 struct Pair halves;
 int i,p,s,id;
 int multiplier,boost,onone;
 int bonus,defbonus,totalhalf,basehalf,noadd;
 int sign,obasehalf,ototalhalf,obonus,odefbonus;
 u32 flags,h;
 unsigned head;
 Ov002Node *node;
 struct Summary *out=gOv002_BattleSides;
 struct Stats *st=stats;
 for(i=0;i<2;i++) {
  p=i==a ? gOv002_Battle.player : gOv002_Battle.other;
  s=i==a ? gOv002_Battle.slot : gOv002_Battle.otherslot;
  if(cached) { *st=*(struct Stats *)(data_ov002_022cd444+p*0xdc+s*0x2c+0x14); id=st->id; }
  else { Ov002_ComputeCardStats(p,s,st); id=Ov002_GetSlotCardIdBeforeAliases(p,s); }
  out->player=p;
  out->slot=s;
  out->mode=data_ov002_022cf08c.players[p&1].slots[s].value;
  out->packed=data_ov002_022cf08c.players[p&1].slots[s].card.index*2+data_ov002_022cf08c.players[p&1].slots[s].card.player;
  out->id=id;
  out->f14=0;
  out->f18=0;
  out->f1c=0;
  out->f20=0;
  out->type=st->type;
  out->attr=st->attr;
  out->f2c=0;
  out->f30=0;
  out->f34=0;
  gOv002_Battle.status[i].value=0;
  st++; out++;
 }
 if(gOv002_Battle.direct) { other->id=0;other->f1c=0;other->f20=0; }
 bonus=0; defbonus=0;
 basehalf=func_ov002_021b2f34(a,gOv002_Battle.slot,0x1381);
 totalhalf=Ov002_CountActiveCardsOf(1-a,0x1905,-1);
 totalhalf+=Ov002_CountActiveCardsOf(a,0x1905,gOv002_Battle.slot);
 halves.attacker=basehalf+totalhalf;
 noadd=0;
 if((stats[a].type==4 || (stats[a].flags&16)) ? 1 : 0) {
  if(Ov002_CountActiveCards(0x1951)) noadd=1;
 }
 if(Ov002_IsCardActiveAt(a,gOv002_Battle.slot,0x1955)) {
  if(Ov002_CountMonsters(1-a)==2) halves.attacker--;
 }
 flags=data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].flags;
 h=data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].active;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
  switch(mine->id) {
  case 0x13a7: if(cached && data_ov002_022cf08c.players[a&1].lifePoints>2000) bonus+=3000; break;
  case 0x14d7: if(cached) bonus+=Ov002_CountInHandByType(a,1)*1000; break;
  case 0x13aa: if(!gOv002_Battle.direct && cached && other->type==15) {bonus+=2000;defbonus+=2000;} break;
  case 0x14cc: if(!gOv002_Battle.direct && cached && other->type && other->type==data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].counter) bonus+=1000; break;
  case 0x1643: if(!gOv002_Battle.direct) bonus+=stats[1-a].baseatk; break;
  case 0x1956: if(mine->mode) {halves.attacker++;stats[a].atk/=2;} break;
  case 0x1aaf: if(Ov002_SlotHasEffect(a,11,mine->id)) {halves.attacker++;stats[a].atk/=2;} break;
  }
  if(cached && !(data_ov002_022cf08c.flags&1)) {
   int n=Ov002_GetBattleStatModifier(mine->id,1);
   if(n!=-1 && n) bonus+=n;
  }
 }
 if(Ov002_SlotHasEffect(a,11,0x1846)) bonus+=func_ov002_021b306c(a,gOv002_Battle.slot,0x1846)*1500;
 if(!gOv002_Battle.direct && func_0202f418(other->id)) {
  int n=Ov002_CountCounters1A90(a,gOv002_Battle.slot);
  n=n*func_ov002_021c2488()*300;
  bonus-=n;defbonus-=n;
 }
 head=data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].chain;
 if(head) do {
  int kind;
  node=&data_ov002_022cf08c.nodes[head];
  kind=node->pair;head=node->next;
  switch(kind) {
  case 0x1119: if(node->kind==4) {stats[a].atk=0;bonus=0;} break;
  case 0x13a7: if(node->value==1) bonus+=3000; break;
  case 0x13aa: bonus+=2000;defbonus+=2000;break;
  case 0x14cc: bonus+=1000;break;
  case 0x152d: stats[a].atk=2400;noadd=1;break;
  }
 }while(head);
 if(Ov002_SlotHasEffect(0,11,0x1257)) {bonus=-bonus;defbonus=-defbonus;}
 for(i=0;i< -halves.attacker;i++) bonus<<=1;
 for(i=0;i<halves.attacker;i++) bonus=(bonus+1)>>1;
 for(i=0;i<totalhalf;i++) defbonus=(defbonus+1)>>1;
 if(noadd) bonus=0;
 stats[a].atk+=bonus;stats[a].def+=defbonus;
 if(!gOv002_Battle.direct) {
  obonus=0; odefbonus=0;
  sign=Ov002_SlotHasEffect(0,11,0x1257) ? -1:1;
  obasehalf=func_ov002_021b2f34(b,gOv002_Battle.otherslot,0x1381);
  ototalhalf=Ov002_CountActiveCardsOf(1-b,0x1905,-1);
  ototalhalf+=Ov002_CountActiveCardsOf(b,0x1905,gOv002_Battle.otherslot);
  halves.defender=obasehalf+ototalhalf;
  onone=0;
  if(stats[a].type==4 || (stats[a].flags&16)) {
   if(Ov002_CountActiveCards(0x1951)) onone=1;
  }
  if(Ov002_IsCardActiveAt(b,gOv002_Battle.otherslot,0x1955)) {
   if(Ov002_CountMonsters(1-b)==2) halves.defender--;
  }
  flags=data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherslot].flags;
  h=data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherslot].active;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
   switch(other->id) {
   case 0x13a7: if((cached && data_ov002_022cf08c.players[b&1].lifePoints>2000) || Ov002_SlotHasEffectValue(b,gOv002_Battle.otherslot,other->id,1)) obonus+=3000;break;
   case 0x13aa: if((cached && mine->type==15) || Ov002_SlotHasEffect(b,gOv002_Battle.otherslot,other->id)) {obonus+=2000;odefbonus+=2000;}break;
   case 0x14cc: if((cached && mine->type && mine->type==data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherslot].counter) || Ov002_SlotHasEffect(b,gOv002_Battle.otherslot,other->id)) obonus+=1000;break;
   case 0x1643: if(!gOv002_Battle.direct) obonus+=stats[a].baseatk;break;
   case 0x1a78: if(cached) other->mode=1;break;
   }
   if(cached && !(data_ov002_022cf08c.flags&1)) {
    int n=Ov002_GetBattleStatModifier(other->id,0);
    if(n!=-1 && n) {
     switch(other->id) {
     case 0x10c6: ototalhalf++;break;
     case 0x1621: stats[a].atk+=200-stats[a].baseatk;break;
     default: obonus+=n;break;
     }
    }
   }
  }
  obonus+=func_ov002_021b4190(b,gOv002_Battle.otherslot,0x1853);
  if(func_0202f418(mine->id)) {
   int n=Ov002_CountCounters1A90(b,gOv002_Battle.otherslot);
   n=n*func_ov002_021c2488()*300;
   obonus-=n;odefbonus-=n;
  }
  for(i=0;i< -halves.defender;i++) obonus<<=1;
  for(i=0;i<halves.defender;i++) obonus=(obonus+1)>>1;
  for(i=0;i<ototalhalf;i++) odefbonus=(odefbonus+1)>>1;
  if(onone) obonus=0;
  stats[1-a].atk+=sign*obonus;stats[1-a].def+=sign*odefbonus;
  multiplier=func_ov002_021b306c(a,gOv002_Battle.slot,0x1238);
  multiplier+=Ov002_IsCardActiveAt(a,gOv002_Battle.slot,0x1ac8);
  boost=0;
  {
   int n=multiplier*((stats[1-a].atk+1)>>1);
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].atk+=n;
  }
  if(apply>1) {
   head=data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].chain;
   if(head) do {
    node=&data_ov002_022cf08c.nodes[head];head=node->next;
    if(node->kind==10) {
     int lo=node->pair&255,hi=(node->pair>>8)&255;
     if(Ov002_IsCardActiveAt(lo,hi,0x1238)) {
      Ov002_QueueCardActivation(lo,hi,data_ov002_022cf08c.players[lo&1].slots[hi].card.index*2+data_ov002_022cf08c.players[lo&1].slots[hi].card.player);
     }
    }
   }while(head);
  }
  if(Card_IsElementalHero(mine->id)) {
   int n=Ov002_GetSpellImmunityMask(a,gOv002_Battle.slot);
   if(Ov002_CountActiveCardsExceptSides(0x18ff,a,n)) boost=1;
  }
  if(Card_IsDestinyHero(mine->id)) {
   int n=Ov002_GetSpellImmunityMask(a,gOv002_Battle.slot);
   if(Ov002_CountActiveCardsExceptSides(0x1a66,a,n)) boost=1;
  }
  if(boost && stats[a].atk<stats[1-a].atk) {
   int n=1000;
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].atk+=sign*n;boost=0;
  }
  {
   int n=func_ov002_021b2fcc(b,gOv002_Battle.otherslot,0x159e);
   if(n) {
    if(stats[1-a].atk>1000) {
     if(apply) func_ov002_021aa3c0(b,gOv002_Battle.otherslot,0x159e,1);
    } else if((mine->mode ? stats[a].def:stats[a].atk)>=2500) {
     if(n>1 && apply) func_ov002_021aa3c0(b,gOv002_Battle.otherslot,0x159e,0);
     if(func_ov002_021b306c(b,gOv002_Battle.otherslot,0x159e)) {
      int m;
      n=2500;
      for(i=0;i< -halves.defender;i++) n<<=1;
      for(i=0;i<halves.defender;i++) n=(n+1)>>1;
      stats[1-a].atk+=sign*n;
      m=((n+1)>>1)*multiplier;
      for(i=0;i< -halves.attacker;i++) m<<=1;
      for(i=0;i<halves.attacker;i++) m=(m+1)>>1;
      stats[a].atk+=sign*m;
     }
    }
   }
  }
  if(boost && stats[a].atk<stats[1-a].atk) {
   int n=1000;
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].atk+=sign*n;
  }
  {
   int n=func_ov002_021b2fcc(a,gOv002_Battle.slot,0x159e);
   if(n) {
    if(stats[a].atk>1000) {
     if(apply) func_ov002_021aa3c0(a,gOv002_Battle.slot,0x159e,1);
    } else if((other->mode ? stats[1-a].def:stats[1-a].atk)>=2500) {
     if(n>1 && apply) func_ov002_021aa3c0(a,gOv002_Battle.slot,0x159e,0);
     if(func_ov002_021b306c(a,gOv002_Battle.slot,0x159e)) {
      n=2500;
      for(i=0;i< -halves.attacker;i++) n<<=1;
      for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
      stats[a].atk+=sign*n;
     }
    }
   }
  }
 }
 if(stats[a].atk>=1300 && apply) func_ov002_021aa3c0(a,gOv002_Battle.slot,0x150a,1);
 if(!gOv002_Battle.direct && stats[1-a].atk>=1300 && apply) func_ov002_021aa3c0(b,gOv002_Battle.otherslot,0x150a,1);
 for(i=0;i<2;i++) {
  gOv002_Battle.result[i].f14=stats[i].baseatk<0 ? 0:stats[i].baseatk;
  gOv002_Battle.result[i].f18=stats[i].basedef<0 ? 0:stats[i].basedef;
  gOv002_Battle.result[i].f1c=stats[i].atk<0 ? 0:stats[i].atk;
  gOv002_Battle.result[i].f20=stats[i].def<0 ? 0:stats[i].def;
  if(apply && !cached && data_ov002_022cd65c[1]==gOv002_Battle.result[i].player) func_ov002_021b0afc(0,stats[i].atk);
 }
}
