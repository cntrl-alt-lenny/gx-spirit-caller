/* func_ov002_021ab980: work out one battle between two cards (or a direct attack): the
 * damage to each player and which cards are destroyed, after all card effects. With
 * "apply" set it also starts the effects that the battle triggers. */
#include "../game/ov002_battle.h"
#include "../game/ov002_duel.h"

extern int Card_IsUnion(int); extern int Card_IsGravekeeper(int); extern int Card_IsDestinyHero(int); extern int Card_GetFlipKind(int);
extern void func_ov002_021ab794(Ov002BattleCard *,Ov002BattleCard *,int);
extern int func_ov002_021b0afc(void *,int);
extern int func_ov002_021b2fcc(int,int,int); extern int func_ov002_021b306c(int,int,int);
extern int func_ov002_021b30d8(int,int,int,int);
extern int func_ov002_021b3538(int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int); extern int func_ov002_021b3f74(int,int,int,int);
extern int func_ov002_021b8f20(int,int); extern int Ov002_IsNormalMonsterInSlot(int,int);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_IsCardActiveAt(int,int,int); extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountActiveCards(int); extern int Ov002_CountActiveMonstersWithFlag18Of(int,int); extern int Ov002_CountFaceUpMonstersOfTypeExcept(int,int,int);
extern int Ov002_CountFaceUpMonstersOfAttribute(int, int);
extern int Ov002_CountMonsters(int); extern int Ov002_IsFieldSpell(int); extern int Ov002_HasPiercingDamage(int,int);
extern int Ov002_GetTrapImmunityMask(int,int); extern int Ov002_GetSlotBaseAttack(int,int); extern unsigned int Ov002_GetSlotAttributeMask(unsigned int,unsigned int); extern int Ov002_SlotHasAttribute(int,int,int);
extern void Ov002_QueueAddSlotEffect(int,int,int,int,u16); extern void Ov002_QueueChangeCountersByEffect(int,int,int,int); extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_AddPlayerEffect(void *,int,int,int);
void func_ov002_021ab980(int apply,int cached) {
 int a=gOv002_Battle.player;
 int b=gOv002_Battle.other;
 Ov002BattleCard *mine=&gOv002_Battle.sides[a];
 Ov002BattleCard *other=&gOv002_Battle.sides[1-a];
 int flag=(data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].flags>>6)&1;
 int oflag=gOv002_Battle.direct ? 0 : (data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherSlot].flags>>6)&1;
 int doubled,i,amount;
 Ov002BattleDamage *d;
 Ov002_GetTrapImmunityMask(a,gOv002_Battle.slot);
 doubled=0;
 for(i=0;i<2;i++) { gOv002_Battle.sides[i].destroy=0; gOv002_Battle.sides[i].unk30=0; gOv002_Battle.sides[i].unk34=0; gOv002_Battle.damage[i].amount=0; }
 if(gOv002_Battle.direct) func_ov002_021ab794(mine,0,mine->atk);
 else {
  amount=other->mode ? other->def:other->atk;
  if(mine->atk==amount) { if(!other->mode && mine->atk>0) { mine->destroy=1;other->destroy=1; } }
  else if(mine->atk>amount) {
   amount=mine->atk-amount;
   if(!other->mode) func_ov002_021ab794(mine,other,amount);
   else {
    if(Ov002_HasPiercingDamage(a,gOv002_Battle.slot)) {
     if(a!=b) func_ov002_021ab794(mine,other,amount); else func_ov002_021ab794(mine,0,amount);
    }
    if(func_ov002_021b30d8(a,gOv002_Battle.slot,0x1408,1-a) || func_ov002_021b30d8(a,gOv002_Battle.slot,0x1625,1-a) || func_ov002_021b30d8(a,gOv002_Battle.slot,0x1496,1-a) || func_ov002_021b30d8(a,gOv002_Battle.slot,0x15ce,1-a) || func_ov002_021b30d8(a,gOv002_Battle.slot,0x1620,1-a)) func_ov002_021ab794(mine,mine,amount);
   }
   other->destroy=1;
  } else {
   amount=amount-mine->atk;
   if(other->mode && Ov002_SlotHasEffect(1-a,11,0x1883)) { amount*=2; doubled=1; }
   else if(other->mode && other->type==6 && Ov002_CountActiveCards(0x19f2)) { amount*=2; doubled=1; }
   func_ov002_021ab794(other,mine,amount);
   if(!other->mode) mine->destroy=1;
   else if(apply) {
    if(Ov002_SlotHasEffect(1-a,11,0x1493)) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x1493,4,0);
    if(Ov002_SlotHasEffect(1-a,11,0x1883)) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x1883,4,0);
    if(Ov002_CountActiveCardsOf(1-a,0x162e,-1)) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x162e,4,0);
   }
  }
 }
 d=gOv002_Battle.damage;
 for(i=0;i<2;i++,d++) {
  if(!d->amount) continue;
  if(d->source!=d->target) {
   if(Ov002_IsCardActiveAt(d->source,d->slot,0x1589)) {
    if(apply) Ov002_AddPlayerEffect(d->source,0x1589,4,(u16)(d->amount>0xffff ? 0xffff:d->amount));
    if(!cached) d->amount=0;
    continue;
   }
   if((data_ov002_022cf08c.players[d->target&1].slots[11].flags>>23)&1) { d->amount=0;continue; }
   if(func_ov002_021b3f74(d->target,11,0x19b8,1)) { d->amount=0;continue; }
  }
  if(d->source==a && Ov002_IsFieldSpell(0x10f4) && Ov002_CountActiveCardsOf(d->target,0x13f7,-1)) { d->amount=0;continue; }
  if(Ov002_CountActiveCards(0x175e)) {
   if(d->target==a && mine->type==17) { d->amount=0;continue; }
   if(!gOv002_Battle.direct && d->target==b && other->type==17) { d->amount=0;continue; }
  }
  if(Ov002_CountActiveCardsOf(d->target,0x179d,-1)) {
   if(Ov002_IsNormalMonsterInSlot(a,mine->slot) && mine->attr<=3) { d->amount=0;continue; }
   if(!gOv002_Battle.direct && Ov002_IsNormalMonsterInSlot(b,other->slot) && other->attr<=3) { d->amount=0;continue; }
  }
  if(Ov002_SlotHasEffect(d->target,11,0x18aa)) { d->amount=0;continue; }
  if(Ov002_CountMonsters(d->target) && Ov002_CountActiveCardsOf(d->target,0x17fe,-1)) { d->amount=0;continue; }
  if(!gOv002_Battle.direct) {
   if(d->target==a && func_ov002_021b2fcc(a,gOv002_Battle.slot,0x1989)) { d->amount=0;continue; }
   if(d->target==b && func_ov002_021b2fcc(b,gOv002_Battle.otherSlot,0x1989)) { d->amount=0;continue; }
  }
  if(Ov002_CountActiveMonstersWithFlag18Of(d->target,0x1a05)) {
   if(d->target==a && Card_IsDestinyHero(mine->id)) { d->amount=0;continue; }
   if(d->target==b && Card_IsDestinyHero(other->id)) { d->amount=0;continue; }
  }
  if(Ov002_IsCardActiveAt(d->target,10,0x1a0c) && data_ov002_022cf08c.players[d->target&1].slots[10].counter>=4) { d->amount=0;continue; }
  if(d->source!=d->target && Ov002_SlotHasEffect(d->target,11,0x1805)) d->amount=0;
 }
 if(func_ov002_021b3f74(a,11,0x151e,4)) for(i=0;i<2;i++) gOv002_Battle.damage[i].amount=0;
 if(mine->atk==other->atk) {
  if(Ov002_CountActiveCardsOf(a,0x15ec,-1)) mine->destroy=0;
  if(Ov002_CountActiveCardsOf(b,0x15ec,-1)) other->destroy=0;
 }
 if(gOv002_Battle.direct) {
  if(!flag) {
   switch(mine->id) {
   case 0x1500: case 0x168d: gOv002_Battle.damage[0].amount=(gOv002_Battle.damage[0].amount+1)>>1;break;
   case 0x1750: gOv002_Battle.damage[0].amount*=2;break;
   }
  }
  if(gOv002_Battle.damage[0].amount && Ov002_SlotHasEffect(a,gOv002_Battle.slot,0x16a3)) gOv002_Battle.damage[0].amount=400;
  if(gOv002_Battle.damage[0].amount && func_ov002_021b30d8(a,gOv002_Battle.slot,0x1663,a)) gOv002_Battle.damage[0].amount=1000;
  if(gOv002_Battle.damage[0].amount && Ov002_SlotHasEffect(a,11,0x1a41)) gOv002_Battle.damage[0].amount=Ov002_GetSlotBaseAttack(a,mine->slot);
  if(gOv002_Battle.damage[0].amount && Ov002_SlotHasEffect(a,11,0x1a52)) gOv002_Battle.damage[0].amount=Ov002_GetSlotBaseAttack(a,mine->slot);
  if(gOv002_Battle.damage[0].amount && Ov002_SlotHasEffect(a,gOv002_Battle.slot,0x1890)) gOv002_Battle.damage[0].amount=0;
 } else {
 if(!flag) {
  switch(mine->id) {
  case 0x12ac: if(other->attr<=7) mine->destroy=0;break;
  case 0x13cb:
   if(data_ov002_022cf08c.turnPlayer==a && data_ov002_022cf08c.phase==3) {
    mine->destroy=0;
    for(i=0;i<2;i++) if(a==gOv002_Battle.damage[i].target && mine->slot==gOv002_Battle.damage[i].targetSlot) gOv002_Battle.damage[i].amount=0;
   }break;
  case 0x147c: if(other->atk>=0x76c) mine->destroy=0;break;
  case 0x14ac: if(func_ov002_021b3538(a,gOv002_Battle.slot)!=0xffff) mine->destroy=0;break;
  case 0x1570: if(Ov002_CountMonsters(mine->player)==1) other->unk34=Card_GetFlipKind(other->id)==1;break;
  case 0x157e: if(Ov002_GetSlotAttributeMask(b,gOv002_Battle.otherSlot)&0x7c) mine->destroy=0;break;
  case 0x1837: case 0x1913: case 0x1962: case 0x19bf: if(cached) break;
  case 0x1437: case 0x1596: case 0x1598: case 0x1645: case 0x1770: case 0x1855: case 0x19ff: case 0x1a00: case 0x1aad: mine->destroy=0;break;
  case 0x1140:
 if(Ov002_SlotHasAttribute(b,gOv002_Battle.otherSlot,2) && apply) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,(u16)mine->id,1,0);break;
  case 0x1441: mine->destroy=0;
  case 0x14af: case 0x1642: case 0x18b8:
   for(i=0;i<2;i++) if(a==gOv002_Battle.damage[i].target) gOv002_Battle.damage[i].amount=0;
   break;
  case 0x14e9: if(mine->atk==other->atk) mine->destroy=0;break;
  case 0x1500: case 0x168d:
   for(i=0;i<2;i++) {
        if(a==gOv002_Battle.damage[i].source && mine->slot==gOv002_Battle.damage[i].slot && 1-a==gOv002_Battle.damage[i].target) gOv002_Battle.damage[i].amount=(gOv002_Battle.damage[i].amount+1)>>1;
   }break;
  case 0x1743:
   if(data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].value==0) {
    mine->destroy=0;
    if(apply) {Ov002_QueueCardActivation(a,mine->slot,mine->packed);Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,(u16)((u8)a|((u8)gOv002_Battle.slot<<8)),6,0);}
   }break;
  case 0x1439:
   if(data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].value==0) mine->destroy=0;
   break;
  case 0x14bc:
 if(Ov002_CountFaceUpMonstersOfTypeExcept(a,3,gOv002_Battle.slot)) other->unk34=Card_GetFlipKind(other->id)==1;break;
  case 0x14b6: case 0x1622: case 0x164d: case 0x1691: other->unk34=func_ov002_021b8f20(b,gOv002_Battle.otherSlot);break;
  case 0x182b: other->unk34=Card_GetFlipKind(other->id)==1;break;
  case 0x18ac: case 0x1adc: other->unk34=a!=b && func_ov002_021b8f20(b,gOv002_Battle.otherSlot);break;
  case 0x1add: case 0x1ade: if(Ov002_SlotHasEffect(a,gOv002_Battle.slot,mine->id)) other->unk34=a!=b && func_ov002_021b8f20(b,gOv002_Battle.otherSlot);break;
  case 0x17e4: case 0x1827: case 0x1861:
   if(Ov002_CountFaceUpMonstersOfAttribute(0,5) || Ov002_CountFaceUpMonstersOfAttribute(1,5)) other->unk34=func_ov002_021b8f20(b,gOv002_Battle.otherSlot);
   break;
  case 0x1949: if(!mine->mode && !data_ov002_022cf08c.players[a&1].handCount) mine->destroy=0;break;
  case 0x1955: if(Ov002_CountMonsters(1-a)==1) mine->destroy=0;break;
  }
 }
 switch(mine->id) {
 case 0x170d:
  if(other->type!=2 && other->type!=3) break;
  if(cached) other->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,(u16)mine->id,4,0);
  break;
 case 0x170e:
  if(other->type!=15 && other->type!=18) break;
  if(cached) other->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,(u16)mine->id,4,0);
  break;
 case 0x1441: case 0x1700: case 0x19a6:
  if(a==b) break;
 case 0x1703:
  if(cached) other->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,(u16)mine->id,4,0);
  break;
 case 0x17d6:
  if(apply && mine->destroy && Ov002_SlotHasEffect(a,gOv002_Battle.slot,0x17d5)) Ov002_AddPlayerEffect(mine->packed&1,(u16)mine->id,4,(u16)mine->packed);
  break;
 case 0x1950:
  if(apply && mine->destroy && other->type==4) Ov002_AddPlayerEffect(mine->packed&1,(u16)mine->id,4,(u16)mine->packed);
  break;
 case 0x1a93:
 if(apply && other->destroy && Ov002_CountCounters1A90(b,gOv002_Battle.otherSlot)) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,(u16)mine->id,4,0);break;
 }
 for(i=0;i<2;i++) {
    if(a==gOv002_Battle.damage[i].source && mine->slot==gOv002_Battle.damage[i].slot && gOv002_Battle.damage[i].amount) {
   if(func_ov002_021b30d8(a,mine->slot,0x1663,1-gOv002_Battle.damage[i].target)) gOv002_Battle.damage[i].amount=1000;
   if(a!=gOv002_Battle.damage[i].target && Ov002_SlotHasEffect(a,mine->slot,0x1890)) gOv002_Battle.damage[i].amount=0;
  }
 }
 if(a!=b) {
  if((data_ov002_022cf08c.players[a&1].slots[11].flags>>23)&1) mine->destroy=0;
  if(Ov002_SlotHasEffect(a,11,0x1805)) mine->destroy=0;
  if(func_ov002_021b3f74(a,11,0x19b8,1)) mine->destroy=0;
 }
 if(mine->destroy && Card_IsGravekeeper(mine->id) && Ov002_SlotHasEffect(a,11,0x1594)) mine->destroy=0;
 if(func_ov002_021b306c(a,gOv002_Battle.slot,0x150a)) mine->destroy=0;
 if(func_ov002_021b306c(a,gOv002_Battle.slot,0x17ff)) mine->destroy=0;
 if(func_ov002_021b306c(a,gOv002_Battle.slot,0x1992)) mine->destroy=0;
 if(func_ov002_021b306c(a,gOv002_Battle.slot,0x1a18)) mine->destroy=0;
 if(func_ov002_021b2fcc(a,gOv002_Battle.slot,0x1957)) mine->destroy=0;
 if(Card_IsDestinyHero(mine->id) && Ov002_CountActiveMonstersWithFlag18Of(a,0x1a05)) mine->destroy=0;

 if(!cached && mine->destroy) {
  unsigned head=data_ov002_022cf08c.players[a&1].slots[gOv002_Battle.slot].chain;
  while(head) {
   Ov002Node *node=&data_ov002_022cf08c.nodes[head]; head=node->next;
   if(node->kind>=6) {
    int p,s,id,blocked=0;
    p=(u8)node->pair; s=(u8)(node->pair>>8);
    id=data_ov002_022cf08c.players[p&1].slots[s].card.id;
    if(node->kind==13 && !flag) blocked=1;
    else if(Card_IsUnion(id) && (node->kind==10 || node->kind==11) && (data_ov002_022cf08c.players[p&1].slots[s].active&~((data_ov002_022cf08c.players[p&1].slots[s].flags>>6)&1)) & ~(((data_ov002_022cf08c.players[p&1].slots[s].flags>>1)|(data_ov002_022cf08c.players[p&1].slots[s].flags>>2))&1)) blocked=1;
    else if(id==0x1989 && ((data_ov002_022cf08c.players[p&1].slots[s].active&~((data_ov002_022cf08c.players[p&1].slots[s].flags>>6)&1)) & ~(((data_ov002_022cf08c.players[p&1].slots[s].flags>>1)|(data_ov002_022cf08c.players[p&1].slots[s].flags>>2))&1))) blocked=1;
    if(blocked) { mine->destroy=0;if(apply) Ov002_QueueAddSlotEffect(p,s,0x15b3,1,0); }
   }
  }
 }
 if(func_ov002_021b8f20(b,gOv002_Battle.otherSlot)) {
  if(Ov002_SlotHasEffectValue(a,gOv002_Battle.slot,0x15ff,1)) {other->unk34=1;if(apply) Ov002_AddPlayerEffect(a,0x15ff,4,(u16)other->packed);}
  if(func_ov002_021b30d8(a,gOv002_Battle.slot,0x165f,b^1)) other->unk34=1;
  if(mine->type==3 && Ov002_CountActiveCardsOf(a,0x14b5,-1)) other->unk34=1+(Ov002_CountActiveCardsOf(a,0x14b5,gOv002_Battle.slot)>0);
 }
 if(apply && Ov002_SlotHasEffect(a,gOv002_Battle.slot,0x18cd)) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,0x18cd,4,0);
 if(!oflag) {
  switch(other->id) {
  case 0x12ac: if(mine->attr<=7) other->destroy=0;break;
  case 0x13cb:
   if(data_ov002_022cf08c.turnPlayer==b && data_ov002_022cf08c.phase==3) {
    other->destroy=0;
    for(i=0;i<2;i++) if(b==gOv002_Battle.damage[i].target && other->slot==gOv002_Battle.damage[i].targetSlot) gOv002_Battle.damage[i].amount=0;
   }break;
  case 0x147c: if(mine->atk>=0x76c) other->destroy=0;break;
  case 0x14ac: if(func_ov002_021b3538(b,gOv002_Battle.otherSlot)!=0xffff) other->destroy=0;break;
  case 0x1570: if(Ov002_CountMonsters(other->player)==1) mine->unk34=Card_GetFlipKind(mine->id)==1;break;
  case 0x157e: if(Ov002_GetSlotAttributeMask(a,gOv002_Battle.slot)&0x7c) other->destroy=0;break;
  case 0x1837: case 0x1913: case 0x1962: case 0x19bf: if(cached) break;
  case 0x1437: case 0x1596: case 0x1598: case 0x1645: case 0x1770: case 0x1855: case 0x19ff: case 0x1a00: case 0x1aad: other->destroy=0;break;
  case 0x1441: other->destroy=0;
  case 0x14af: case 0x1642: case 0x18b8:
   for(i=0;i<2;i++) if(b==gOv002_Battle.damage[i].target) gOv002_Battle.damage[i].amount=0;
   break;
  case 0x14e9: if(mine->atk==other->atk) other->destroy=0;break;
  case 0x1292:
   if(!doubled) for(i=0;i<2;i++) if(1-b==gOv002_Battle.damage[i].target) gOv002_Battle.damage[i].amount*=2;break;
  case 0x1500: case 0x168d:
   for(i=0;i<2;i++) {
        if(b==gOv002_Battle.damage[i].source && other->slot==gOv002_Battle.damage[i].slot && 1-b==gOv002_Battle.damage[i].target) gOv002_Battle.damage[i].amount=(gOv002_Battle.damage[i].amount+1)>>1;
   }break;
  case 0x1743:
   if(data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherSlot].value==0) {
    other->destroy=0;
    if(apply) {Ov002_QueueCardActivation(b,other->slot,other->packed);Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,(u16)((u8)b|((u8)gOv002_Battle.otherSlot<<8)),6,0);}
   }break;
  case 0x1439:
   if(data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherSlot].value==0) other->destroy=0;
   if(apply) {Ov002_QueueCardActivation(b,other->slot,other->packed);Ov002_QueueChangeCountersByEffect(a,gOv002_Battle.slot,1,0x1439);}
   break;
  case 0x14b6: case 0x1622: case 0x164d: case 0x1691: mine->unk34=func_ov002_021b8f20(a,gOv002_Battle.slot);break;
  case 0x182b: mine->unk34=Card_GetFlipKind(mine->id)==1;break;
  case 0x18ac: case 0x1adc: mine->unk34=a!=b && func_ov002_021b8f20(a,gOv002_Battle.slot);break;
  case 0x1add: case 0x1ade: if(Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,other->id)) mine->unk34=a!=b && func_ov002_021b8f20(a,gOv002_Battle.slot);break;
  case 0x17e4: case 0x1827: case 0x1861:
   if(Ov002_CountFaceUpMonstersOfAttribute(0,5) || Ov002_CountFaceUpMonstersOfAttribute(1,5)) mine->unk34=func_ov002_021b8f20(a,gOv002_Battle.slot);
   break;
  case 0x1949: if(!other->mode && !data_ov002_022cf08c.players[b&1].handCount) other->destroy=0;break;
  case 0x1955: if(Ov002_CountMonsters(1-b)==1) other->destroy=0;break;
  }
 }
 switch(other->id) {
 case 0x170d:
  if(mine->type!=2 && mine->type!=3) break;
  if(cached) mine->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,(u16)other->id,4,0);
  break;
 case 0x170e:
  if(mine->type!=15 && mine->type!=18) break;
  if(cached) mine->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,(u16)other->id,4,0);
  break;
 case 0x1441: case 0x1700: case 0x19a6:
  if(a==b) break;
 case 0x1703:
  if(cached) mine->unk30=1;
  if(apply) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,(u16)other->id,4,0);
  break;
 case 0x17d6:
  if(apply && other->destroy && Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0x17d5)) Ov002_AddPlayerEffect(other->packed&1,(u16)other->id,4,(u16)other->packed);
  break;
 case 0x1950:
  if(apply && other->destroy && mine->type==4) Ov002_AddPlayerEffect(other->packed&1,(u16)other->id,4,(u16)other->packed);
  break;
 }
 for(i=0;i<2;i++) {
    if(b==gOv002_Battle.damage[i].source && other->slot==gOv002_Battle.damage[i].slot && gOv002_Battle.damage[i].amount) {
   if(func_ov002_021b30d8(b,other->slot,0x1663,1-gOv002_Battle.damage[i].target)) gOv002_Battle.damage[i].amount=1000;
   if(b!=gOv002_Battle.damage[i].target && Ov002_SlotHasEffect(b,other->slot,0x1890)) gOv002_Battle.damage[i].amount=0;
  }
 }
 if(a!=b) {
  if((data_ov002_022cf08c.players[b&1].slots[11].flags>>23)&1) other->destroy=0;
  if(Ov002_SlotHasEffect(b,11,0x1805)) other->destroy=0;
  if(func_ov002_021b3f74(b,11,0x19b8,1)) other->destroy=0;
 }
 if(other->destroy && Card_IsGravekeeper(other->id) && Ov002_SlotHasEffect(b,11,0x1594)) other->destroy=0;
 if(func_ov002_021b306c(b,gOv002_Battle.otherSlot,0x150a)) other->destroy=0;
 if(func_ov002_021b306c(b,gOv002_Battle.otherSlot,0x17ff)) other->destroy=0;
 if(func_ov002_021b306c(b,gOv002_Battle.otherSlot,0x1992)) other->destroy=0;
 if(func_ov002_021b306c(b,gOv002_Battle.otherSlot,0x1a18)) other->destroy=0;
 if(func_ov002_021b2fcc(b,gOv002_Battle.otherSlot,0x1957)) other->destroy=0;
 if(Card_IsDestinyHero(other->id) && Ov002_CountActiveMonstersWithFlag18Of(b,0x1a05)) other->destroy=0;
 if(Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0x1aac)) other->destroy=0;
 if(Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0x1b2c)) other->destroy=0;
 if(!cached && other->destroy) {
  unsigned head=data_ov002_022cf08c.players[b&1].slots[gOv002_Battle.otherSlot].chain;
  while(head) {
   Ov002Node *node=&data_ov002_022cf08c.nodes[head]; head=node->next;
   if(node->kind>=6) {
    int p,s,id,blocked=0;
    p=(u8)node->pair; s=(u8)(node->pair>>8);
    id=data_ov002_022cf08c.players[p&1].slots[s].card.id;
    if(node->kind==13 && !oflag) blocked=1;
    else if(Card_IsUnion(id) && (node->kind==10 || node->kind==11) && (data_ov002_022cf08c.players[p&1].slots[s].active&~((data_ov002_022cf08c.players[p&1].slots[s].flags>>6)&1)) & ~(((data_ov002_022cf08c.players[p&1].slots[s].flags>>1)|(data_ov002_022cf08c.players[p&1].slots[s].flags>>2))&1)) blocked=1;
    else if(id==0x1989 && ((data_ov002_022cf08c.players[p&1].slots[s].active&~((data_ov002_022cf08c.players[p&1].slots[s].flags>>6)&1)) & ~(((data_ov002_022cf08c.players[p&1].slots[s].flags>>1)|(data_ov002_022cf08c.players[p&1].slots[s].flags>>2))&1))) blocked=1;
    if(blocked) { other->destroy=0;if(apply) Ov002_QueueAddSlotEffect(p,s,0x15b3,1,0); }
   }
  }
 }
 if(func_ov002_021b8f20(a,gOv002_Battle.slot)) {
  if(func_ov002_021b30d8(b,gOv002_Battle.otherSlot,0x165f,a^1)) mine->unk34=1;
  if(other->type==3 && Ov002_CountActiveCardsOf(b,0x14b5,-1)) mine->unk34=1+(Ov002_CountActiveCardsOf(b,0x14b5,gOv002_Battle.otherSlot)>0);
 }
 if(apply && Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0x18cd)) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x18cd,4,0);
 if(apply) {
  if(func_ov002_021b2fcc(a,gOv002_Battle.slot,0x1392) && other->type==1) Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,0x1392,1,0);
  if(func_ov002_021b2fcc(b,gOv002_Battle.otherSlot,0x1392) && mine->type==1) Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x1392,1,0);
 }
 }
 if(!gOv002_Battle.direct && !cached) {
  if(mine->destroy && !flag && mine->id==0x18f1) {
   if(!Ov002_SlotHasEffect(a,gOv002_Battle.slot,0xfb6)) {
    mine->destroy=0;
    if(apply) { Ov002_QueueCardActivation(a,mine->slot,mine->packed);Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0xfb6,2,0);Ov002_QueueAddSlotEffect(a,gOv002_Battle.slot,0x18f1,4,0); }
   } else if(Ov002_SlotHasEffect(a,gOv002_Battle.slot,0x18f1)) mine->destroy=0;
  }
  if(other->destroy && !oflag && other->id==0x18f1) {
   if(apply) {
    if(!Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0xfb6)) {other->destroy=0;Ov002_QueueCardActivation(b,other->slot,other->packed);Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,0xfb6,2,0);Ov002_QueueAddSlotEffect(b,gOv002_Battle.otherSlot,0x18f1,4,0);}
   } else if(Ov002_SlotHasEffect(b,gOv002_Battle.otherSlot,0x18f1)) other->destroy=0;
  }
 }
 if(apply && a!=b && mine->destroy && other->destroy) func_ov002_021b0afc(17,1);
 if(!mine->destroy) mine->unk34=0;
 if(!other->destroy) other->unk34=0;
 if(mine->destroy && other->destroy) { if(mine->unk34<2) mine->unk34=0; if(other->unk34<2) other->unk34=0; }
 gOv002_Battle.damage[0].amount=gOv002_Battle.damage[0].amount>0xffff ? 0xffff : gOv002_Battle.damage[0].amount;
 gOv002_Battle.damage[1].amount=gOv002_Battle.damage[1].amount>0xffff ? 0xffff : gOv002_Battle.damage[1].amount;
}
