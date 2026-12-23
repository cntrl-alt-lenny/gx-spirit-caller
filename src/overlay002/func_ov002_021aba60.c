/* func_ov002_021aba60: work out one battle between two cards (or a direct attack): the
 * damage to each player and which cards are destroyed, after all card effects. With
 * "apply" set it also starts the effects that the battle triggers. */
typedef unsigned char u8; typedef unsigned short u16;
typedef unsigned int u32;
struct Summary { int player,slot,mode,packed,id,f14,f18,atk,def,type,attr,destroy,f30,f34; };
struct Damage { u32 amount; int source,slot,target,targetslot; };
struct State { int player,other,direct,f0c,f10,f14,f18,slot,otherslot; int f24,f28; struct Summary sides[2]; struct Damage damage[2]; };
struct Card { unsigned id:13; unsigned rest:19; };
struct Row { struct Card card; u16 f4,f6,active,fa; u32 fc,flags; };
struct Player { char pad[0xc]; u32 fc; char pad10[0x20]; struct Row rows[5]; char pad94[112]; u32 count; char pad108[20]; u32 flags; char tail[1864]; };
struct Node { u16 pair; u16 kind:4; u16 rest:12; u16 value,next; };
extern struct State data_ov002_022cd3f4;
struct Game { struct Player players[2]; char pad10d0[0x414]; struct Node nodes[256]; char pad1ce4[8]; int f1cec,f1cf0,f1cf4,f1cf8; };
extern struct Game data_ov002_022cf16c;
extern int func_0202e340(int); extern int func_0202e5ac(int); extern int func_0202ed90(int); extern int func_0202f9e8(int);
extern void func_ov002_021ab874(struct Summary *,struct Summary *,int);
extern int func_ov002_021b0bdc(void *,int);
/* The forwarding C definitions say void, but this original caller consumes r0. */
extern int func_ov002_021b30ac(int,int,int); extern int func_ov002_021b314c(int,int,int);
extern int func_ov002_021b31b8(int,int,int,int);
extern int func_ov002_021b3618(int,int);
extern int func_ov002_021b3ecc(int,int,int);
extern int func_ov002_021b3fd8(int,int,int,int); extern int func_ov002_021b4054(int,int,int,int);
extern int func_ov002_021b9000(int,int); extern int func_ov002_021b90a8(int,int);
/* This caller supplies two arguments to the four-argument forwarding definition. */
extern int func_ov002_021b9ea4();
extern int func_ov002_021baca8(int,int,int); extern int func_ov002_021bae7c(int,int,int);
extern int func_ov002_021bb068(int); extern int func_ov002_021bb5a8(int,int); extern int func_ov002_021bbbc0(int,int,int);
/* The original supplies only r0 and r1 to this four-argument forwarding definition. */
extern int func_ov002_021bbd04();
extern int func_ov002_021bbf50(int); extern int func_ov002_021bd6c8(int); extern int func_ov002_021c0be4(int,int);
extern int func_ov002_021c1d4c(int,int); extern int func_ov002_021c848c(int,int); extern unsigned int func_ov002_021c92fc(unsigned int,unsigned int); extern int func_ov002_021c93cc(int,int,int);
extern int func_ov002_021d59cc(int,int,int,int,u16); extern void func_ov002_021d94ac(int,int,int,int); extern void func_ov002_021df62c(int,int,int);
extern void func_ov002_021e276c(void *,int,int,int);
void func_ov002_021aba60(int apply,int cached) {
 int a=data_ov002_022cd3f4.player;
 int b=data_ov002_022cd3f4.other;
 struct Summary *mine=&data_ov002_022cd3f4.sides[a];
 struct Summary *other=&data_ov002_022cd3f4.sides[1-a];
 int flag=(data_ov002_022cf16c.players[a&1].rows[data_ov002_022cd3f4.slot].flags>>6)&1;
 int oflag=data_ov002_022cd3f4.direct ? 0 : (data_ov002_022cf16c.players[b&1].rows[data_ov002_022cd3f4.otherslot].flags>>6)&1;
 int doubled,i,amount;
 struct Damage *d;
 func_ov002_021c1d4c(a,data_ov002_022cd3f4.slot);
 doubled=0;
 for(i=0;i<2;i++) { data_ov002_022cd3f4.sides[i].destroy=0; data_ov002_022cd3f4.sides[i].f30=0; data_ov002_022cd3f4.sides[i].f34=0; data_ov002_022cd3f4.damage[i].amount=0; }
 if(data_ov002_022cd3f4.direct) func_ov002_021ab874(mine,0,mine->atk);
 else {
  amount=other->mode ? other->def:other->atk;
  if(mine->atk==amount) { if(!other->mode && mine->atk>0) { mine->destroy=1;other->destroy=1; } }
  else if(mine->atk>amount) {
   amount=mine->atk-amount;
   if(!other->mode) func_ov002_021ab874(mine,other,amount);
   else {
    if(func_ov002_021c0be4(a,data_ov002_022cd3f4.slot)) {
     if(a!=b) func_ov002_021ab874(mine,other,amount); else func_ov002_021ab874(mine,0,amount);
    }
    if(func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x1408,1-a) || func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x1625,1-a) || func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x1496,1-a) || func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x15ce,1-a) || func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x1620,1-a)) func_ov002_021ab874(mine,mine,amount);
   }
   other->destroy=1;
  } else {
   amount=amount-mine->atk;
   if(other->mode && func_ov002_021b3ecc(1-a,11,0x1883)) { amount*=2; doubled=1; }
   else if(other->mode && other->type==6 && func_ov002_021bb068(0x19f2)) { amount*=2; doubled=1; }
   func_ov002_021ab874(other,mine,amount);
   if(!other->mode) mine->destroy=1;
   else if(apply) {
    if(func_ov002_021b3ecc(1-a,11,0x1493)) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x1493,4,0);
    if(func_ov002_021b3ecc(1-a,11,0x1883)) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x1883,4,0);
    if(func_ov002_021bae7c(1-a,0x162e,-1)) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x162e,4,0);
   }
  }
 }
 d=data_ov002_022cd3f4.damage;
 for(i=0;i<2;i++,d++) {
  if(!d->amount) continue;
  if(d->source!=d->target) {
   if(func_ov002_021baca8(d->source,d->slot,0x1589)) {
    if(apply) func_ov002_021e276c(d->source,0x1589,4,(u16)(d->amount>0xffff ? 0xffff:d->amount));
    if(!cached) d->amount=0;
    continue;
   }
   if((data_ov002_022cf16c.players[d->target&1].flags>>23)&1) { d->amount=0;continue; }
   if(func_ov002_021b4054(d->target,11,0x19b8,1)) { d->amount=0;continue; }
  }
  if(d->source==a && func_ov002_021bd6c8(0x10f4) && func_ov002_021bae7c(d->target,0x13f7,-1)) { d->amount=0;continue; }
  if(func_ov002_021bb068(0x175e)) {
   if(d->target==a && mine->type==17) { d->amount=0;continue; }
   if(!data_ov002_022cd3f4.direct && d->target==b && other->type==17) { d->amount=0;continue; }
  }
  if(func_ov002_021bae7c(d->target,0x179d,-1)) {
   if(func_ov002_021b90a8(a,mine->slot) && mine->attr<=3) { d->amount=0;continue; }
   if(!data_ov002_022cd3f4.direct && func_ov002_021b90a8(b,other->slot) && other->attr<=3) { d->amount=0;continue; }
  }
  if(func_ov002_021b3ecc(d->target,11,0x18aa)) { d->amount=0;continue; }
  if(func_ov002_021bbf50(d->target) && func_ov002_021bae7c(d->target,0x17fe,-1)) { d->amount=0;continue; }
  if(!data_ov002_022cd3f4.direct) {
   if(d->target==a && func_ov002_021b30ac(a,data_ov002_022cd3f4.slot,0x1989)) { d->amount=0;continue; }
   if(d->target==b && func_ov002_021b30ac(b,data_ov002_022cd3f4.otherslot,0x1989)) { d->amount=0;continue; }
  }
  if(func_ov002_021bb5a8(d->target,0x1a05)) {
   if(d->target==a && func_0202ed90(mine->id)) { d->amount=0;continue; }
   if(d->target==b && func_0202ed90(other->id)) { d->amount=0;continue; }
  }
  if(func_ov002_021baca8(d->target,10,0x1a0c) && data_ov002_022cf16c.players[d->target&1].count>=4) { d->amount=0;continue; }
  if(d->source!=d->target && func_ov002_021b3ecc(d->target,11,0x1805)) d->amount=0;
 }
 if(func_ov002_021b4054(a,11,0x151e,4)) for(i=0;i<2;i++) data_ov002_022cd3f4.damage[i].amount=0;
 if(mine->atk==other->atk) {
  if(func_ov002_021bae7c(a,0x15ec,-1)) mine->destroy=0;
  if(func_ov002_021bae7c(b,0x15ec,-1)) other->destroy=0;
 }
 if(data_ov002_022cd3f4.direct) {
  if(!flag) {
   switch(mine->id) {
   case 0x1500: case 0x168d: data_ov002_022cd3f4.damage[0].amount=(data_ov002_022cd3f4.damage[0].amount+1)>>1;break;
   case 0x1750: data_ov002_022cd3f4.damage[0].amount*=2;break;
   }
  }
  if(data_ov002_022cd3f4.damage[0].amount && func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0x16a3)) data_ov002_022cd3f4.damage[0].amount=400;
  if(data_ov002_022cd3f4.damage[0].amount && func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x1663,a)) data_ov002_022cd3f4.damage[0].amount=1000;
  if(data_ov002_022cd3f4.damage[0].amount && func_ov002_021b3ecc(a,11,0x1a41)) data_ov002_022cd3f4.damage[0].amount=func_ov002_021c848c(a,mine->slot);
  if(data_ov002_022cd3f4.damage[0].amount && func_ov002_021b3ecc(a,11,0x1a52)) data_ov002_022cd3f4.damage[0].amount=func_ov002_021c848c(a,mine->slot);
  if(data_ov002_022cd3f4.damage[0].amount && func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0x1890)) data_ov002_022cd3f4.damage[0].amount=0;
 } else {
 if(!flag) {
  switch(mine->id) {
  case 0x12ac: if(other->attr<=7) mine->destroy=0;break;
  case 0x13cb:
   if(data_ov002_022cf16c.f1cec==a && data_ov002_022cf16c.f1cf8==3) {
    mine->destroy=0;
    for(i=0;i<2;i++) if(a==data_ov002_022cd3f4.damage[i].target && mine->slot==data_ov002_022cd3f4.damage[i].targetslot) data_ov002_022cd3f4.damage[i].amount=0;
   }break;
  case 0x147c: if(other->atk>=0x76c) mine->destroy=0;break;
  case 0x14ac: if(func_ov002_021b3618(a,data_ov002_022cd3f4.slot)!=0xffff) mine->destroy=0;break;
  case 0x1570: if(func_ov002_021bbf50(mine->player)==1) other->f34=func_0202f9e8(other->id)==1;break;
  case 0x157e: if(func_ov002_021c92fc(b,data_ov002_022cd3f4.otherslot)&0x7c) mine->destroy=0;break;
  case 0x1837: case 0x1913: case 0x1962: case 0x19bf: if(cached) break;
  case 0x1437: case 0x1596: case 0x1598: case 0x1645: case 0x1770: case 0x1855: case 0x19ff: case 0x1a00: case 0x1aad: mine->destroy=0;break;
  case 0x1140:
 if(func_ov002_021c93cc(b,data_ov002_022cd3f4.otherslot,2) && apply) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,(u16)mine->id,1,0);break;
  case 0x1441: mine->destroy=0;
  case 0x14af: case 0x1642: case 0x18b8:
   for(i=0;i<2;i++) if(a==data_ov002_022cd3f4.damage[i].target) data_ov002_022cd3f4.damage[i].amount=0;
   break;
  case 0x14e9: if(mine->atk==other->atk) mine->destroy=0;break;
  case 0x1500: case 0x168d:
   for(i=0;i<2;i++) {
        if(a==data_ov002_022cd3f4.damage[i].source && mine->slot==data_ov002_022cd3f4.damage[i].slot && 1-a==data_ov002_022cd3f4.damage[i].target) data_ov002_022cd3f4.damage[i].amount=(data_ov002_022cd3f4.damage[i].amount+1)>>1;
   }break;
  case 0x1743:
   if(data_ov002_022cf16c.players[a&1].rows[data_ov002_022cd3f4.slot].f6==0) {
    mine->destroy=0;
    if(apply) {func_ov002_021df62c(a,mine->slot,mine->packed);func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,(u16)((u8)a|((u8)data_ov002_022cd3f4.slot<<8)),6,0);}
   }break;
  case 0x1439:
   if(data_ov002_022cf16c.players[a&1].rows[data_ov002_022cd3f4.slot].f6==0) mine->destroy=0;
   break;
  case 0x14bc:
 if(func_ov002_021bbbc0(a,3,data_ov002_022cd3f4.slot)) other->f34=func_0202f9e8(other->id)==1;break;
  case 0x14b6: case 0x1622: case 0x164d: case 0x1691: other->f34=func_ov002_021b9000(b,data_ov002_022cd3f4.otherslot);break;
  case 0x182b: other->f34=func_0202f9e8(other->id)==1;break;
  case 0x18ac: case 0x1adc: other->f34=a!=b && func_ov002_021b9000(b,data_ov002_022cd3f4.otherslot);break;
  case 0x1add: case 0x1ade: if(func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,mine->id)) other->f34=a!=b && func_ov002_021b9000(b,data_ov002_022cd3f4.otherslot);break;
  case 0x17e4: case 0x1827: case 0x1861:
   if(func_ov002_021bbd04(0,5) || func_ov002_021bbd04(1,5)) other->f34=func_ov002_021b9000(b,data_ov002_022cd3f4.otherslot);
   break;
  case 0x1949: if(!mine->mode && !data_ov002_022cf16c.players[a&1].fc) mine->destroy=0;break;
  case 0x1955: if(func_ov002_021bbf50(1-a)==1) mine->destroy=0;break;
  }
 }
 switch(mine->id) {
 case 0x170d:
  if(other->type!=2 && other->type!=3) break;
  if(cached) other->f30=1;
  if(apply) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,(u16)mine->id,4,0);
  break;
 case 0x170e:
  if(other->type!=15 && other->type!=18) break;
  if(cached) other->f30=1;
  if(apply) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,(u16)mine->id,4,0);
  break;
 case 0x1441: case 0x1700: case 0x19a6:
  if(a==b) break;
 case 0x1703:
  if(cached) other->f30=1;
  if(apply) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,(u16)mine->id,4,0);
  break;
 case 0x17d6:
  if(apply && mine->destroy && func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0x17d5)) func_ov002_021e276c(mine->packed&1,(u16)mine->id,4,(u16)mine->packed);
  break;
 case 0x1950:
  if(apply && mine->destroy && other->type==4) func_ov002_021e276c(mine->packed&1,(u16)mine->id,4,(u16)mine->packed);
  break;
 case 0x1a93:
 if(apply && other->destroy && func_ov002_021b9ea4(b,data_ov002_022cd3f4.otherslot)) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,(u16)mine->id,4,0);break;
 }
 for(i=0;i<2;i++) {
    if(a==data_ov002_022cd3f4.damage[i].source && mine->slot==data_ov002_022cd3f4.damage[i].slot && data_ov002_022cd3f4.damage[i].amount) {
   if(func_ov002_021b31b8(a,mine->slot,0x1663,1-data_ov002_022cd3f4.damage[i].target)) data_ov002_022cd3f4.damage[i].amount=1000;
   if(a!=data_ov002_022cd3f4.damage[i].target && func_ov002_021b3ecc(a,mine->slot,0x1890)) data_ov002_022cd3f4.damage[i].amount=0;
  }
 }
 if(a!=b) {
  if((data_ov002_022cf16c.players[a&1].flags>>23)&1) mine->destroy=0;
  if(func_ov002_021b3ecc(a,11,0x1805)) mine->destroy=0;
  if(func_ov002_021b4054(a,11,0x19b8,1)) mine->destroy=0;
 }
 if(mine->destroy && func_0202e5ac(mine->id) && func_ov002_021b3ecc(a,11,0x1594)) mine->destroy=0;
 if(func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x150a)) mine->destroy=0;
 if(func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x17ff)) mine->destroy=0;
 if(func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x1992)) mine->destroy=0;
 if(func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x1a18)) mine->destroy=0;
 if(func_ov002_021b30ac(a,data_ov002_022cd3f4.slot,0x1957)) mine->destroy=0;
 if(func_0202ed90(mine->id) && func_ov002_021bb5a8(a,0x1a05)) mine->destroy=0;

 if(!cached && mine->destroy) {
  unsigned head=data_ov002_022cf16c.players[a&1].rows[data_ov002_022cd3f4.slot].fa;
  while(head) {
   struct Node *node=&data_ov002_022cf16c.nodes[head]; head=node->next;
   if(node->kind>=6) {
    int p,s,id,blocked=0;
    p=(u8)node->pair; s=(u8)(node->pair>>8);
    id=data_ov002_022cf16c.players[p&1].rows[s].card.id;
    if(node->kind==13 && !flag) blocked=1;
    else if(func_0202e340(id) && (node->kind==10 || node->kind==11) && (data_ov002_022cf16c.players[p&1].rows[s].active&~((data_ov002_022cf16c.players[p&1].rows[s].flags>>6)&1)) & ~(((data_ov002_022cf16c.players[p&1].rows[s].flags>>1)|(data_ov002_022cf16c.players[p&1].rows[s].flags>>2))&1)) blocked=1;
    else if(id==0x1989 && ((data_ov002_022cf16c.players[p&1].rows[s].active&~((data_ov002_022cf16c.players[p&1].rows[s].flags>>6)&1)) & ~(((data_ov002_022cf16c.players[p&1].rows[s].flags>>1)|(data_ov002_022cf16c.players[p&1].rows[s].flags>>2))&1))) blocked=1;
    if(blocked) { mine->destroy=0;if(apply) func_ov002_021d59cc(p,s,0x15b3,1,0); }
   }
  }
 }
 if(func_ov002_021b9000(b,data_ov002_022cd3f4.otherslot)) {
  if(func_ov002_021b3fd8(a,data_ov002_022cd3f4.slot,0x15ff,1)) {other->f34=1;if(apply) func_ov002_021e276c(a,0x15ff,4,(u16)other->packed);}
  if(func_ov002_021b31b8(a,data_ov002_022cd3f4.slot,0x165f,b^1)) other->f34=1;
  if(mine->type==3 && func_ov002_021bae7c(a,0x14b5,-1)) other->f34=1+(func_ov002_021bae7c(a,0x14b5,data_ov002_022cd3f4.slot)>0);
 }
 if(apply && func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0x18cd)) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,0x18cd,4,0);
 if(!oflag) {
  switch(other->id) {
  case 0x12ac: if(mine->attr<=7) other->destroy=0;break;
  case 0x13cb:
   if(data_ov002_022cf16c.f1cec==b && data_ov002_022cf16c.f1cf8==3) {
    other->destroy=0;
    for(i=0;i<2;i++) if(b==data_ov002_022cd3f4.damage[i].target && other->slot==data_ov002_022cd3f4.damage[i].targetslot) data_ov002_022cd3f4.damage[i].amount=0;
   }break;
  case 0x147c: if(mine->atk>=0x76c) other->destroy=0;break;
  case 0x14ac: if(func_ov002_021b3618(b,data_ov002_022cd3f4.otherslot)!=0xffff) other->destroy=0;break;
  case 0x1570: if(func_ov002_021bbf50(other->player)==1) mine->f34=func_0202f9e8(mine->id)==1;break;
  case 0x157e: if(func_ov002_021c92fc(a,data_ov002_022cd3f4.slot)&0x7c) other->destroy=0;break;
  case 0x1837: case 0x1913: case 0x1962: case 0x19bf: if(cached) break;
  case 0x1437: case 0x1596: case 0x1598: case 0x1645: case 0x1770: case 0x1855: case 0x19ff: case 0x1a00: case 0x1aad: other->destroy=0;break;
  case 0x1441: other->destroy=0;
  case 0x14af: case 0x1642: case 0x18b8:
   for(i=0;i<2;i++) if(b==data_ov002_022cd3f4.damage[i].target) data_ov002_022cd3f4.damage[i].amount=0;
   break;
  case 0x14e9: if(mine->atk==other->atk) other->destroy=0;break;
  case 0x1292:
   if(!doubled) for(i=0;i<2;i++) if(1-b==data_ov002_022cd3f4.damage[i].target) data_ov002_022cd3f4.damage[i].amount*=2;break;
  case 0x1500: case 0x168d:
   for(i=0;i<2;i++) {
        if(b==data_ov002_022cd3f4.damage[i].source && other->slot==data_ov002_022cd3f4.damage[i].slot && 1-b==data_ov002_022cd3f4.damage[i].target) data_ov002_022cd3f4.damage[i].amount=(data_ov002_022cd3f4.damage[i].amount+1)>>1;
   }break;
  case 0x1743:
   if(data_ov002_022cf16c.players[b&1].rows[data_ov002_022cd3f4.otherslot].f6==0) {
    other->destroy=0;
    if(apply) {func_ov002_021df62c(b,other->slot,other->packed);func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,(u16)((u8)b|((u8)data_ov002_022cd3f4.otherslot<<8)),6,0);}
   }break;
  case 0x1439:
   if(data_ov002_022cf16c.players[b&1].rows[data_ov002_022cd3f4.otherslot].f6==0) other->destroy=0;
   if(apply) {func_ov002_021df62c(b,other->slot,other->packed);func_ov002_021d94ac(a,data_ov002_022cd3f4.slot,1,0x1439);}
   break;
  case 0x14b6: case 0x1622: case 0x164d: case 0x1691: mine->f34=func_ov002_021b9000(a,data_ov002_022cd3f4.slot);break;
  case 0x182b: mine->f34=func_0202f9e8(mine->id)==1;break;
  case 0x18ac: case 0x1adc: mine->f34=a!=b && func_ov002_021b9000(a,data_ov002_022cd3f4.slot);break;
  case 0x1add: case 0x1ade: if(func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,other->id)) mine->f34=a!=b && func_ov002_021b9000(a,data_ov002_022cd3f4.slot);break;
  case 0x17e4: case 0x1827: case 0x1861:
   if(func_ov002_021bbd04(0,5) || func_ov002_021bbd04(1,5)) mine->f34=func_ov002_021b9000(a,data_ov002_022cd3f4.slot);
   break;
  case 0x1949: if(!other->mode && !data_ov002_022cf16c.players[b&1].fc) other->destroy=0;break;
  case 0x1955: if(func_ov002_021bbf50(1-b)==1) other->destroy=0;break;
  }
 }
 switch(other->id) {
 case 0x170d:
  if(mine->type!=2 && mine->type!=3) break;
  if(cached) mine->f30=1;
  if(apply) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,(u16)other->id,4,0);
  break;
 case 0x170e:
  if(mine->type!=15 && mine->type!=18) break;
  if(cached) mine->f30=1;
  if(apply) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,(u16)other->id,4,0);
  break;
 case 0x1441: case 0x1700: case 0x19a6:
  if(a==b) break;
 case 0x1703:
  if(cached) mine->f30=1;
  if(apply) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,(u16)other->id,4,0);
  break;
 case 0x17d6:
  if(apply && other->destroy && func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0x17d5)) func_ov002_021e276c(other->packed&1,(u16)other->id,4,(u16)other->packed);
  break;
 case 0x1950:
  if(apply && other->destroy && mine->type==4) func_ov002_021e276c(other->packed&1,(u16)other->id,4,(u16)other->packed);
  break;
 }
 for(i=0;i<2;i++) {
    if(b==data_ov002_022cd3f4.damage[i].source && other->slot==data_ov002_022cd3f4.damage[i].slot && data_ov002_022cd3f4.damage[i].amount) {
   if(func_ov002_021b31b8(b,other->slot,0x1663,1-data_ov002_022cd3f4.damage[i].target)) data_ov002_022cd3f4.damage[i].amount=1000;
   if(b!=data_ov002_022cd3f4.damage[i].target && func_ov002_021b3ecc(b,other->slot,0x1890)) data_ov002_022cd3f4.damage[i].amount=0;
  }
 }
 if(a!=b) {
  if((data_ov002_022cf16c.players[b&1].flags>>23)&1) other->destroy=0;
  if(func_ov002_021b3ecc(b,11,0x1805)) other->destroy=0;
  if(func_ov002_021b4054(b,11,0x19b8,1)) other->destroy=0;
 }
 if(other->destroy && func_0202e5ac(other->id) && func_ov002_021b3ecc(b,11,0x1594)) other->destroy=0;
 if(func_ov002_021b314c(b,data_ov002_022cd3f4.otherslot,0x150a)) other->destroy=0;
 if(func_ov002_021b314c(b,data_ov002_022cd3f4.otherslot,0x17ff)) other->destroy=0;
 if(func_ov002_021b314c(b,data_ov002_022cd3f4.otherslot,0x1992)) other->destroy=0;
 if(func_ov002_021b314c(b,data_ov002_022cd3f4.otherslot,0x1a18)) other->destroy=0;
 if(func_ov002_021b30ac(b,data_ov002_022cd3f4.otherslot,0x1957)) other->destroy=0;
 if(func_0202ed90(other->id) && func_ov002_021bb5a8(b,0x1a05)) other->destroy=0;
 if(func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0x1aac)) other->destroy=0;
 if(func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0x1b2c)) other->destroy=0;
 if(!cached && other->destroy) {
  unsigned head=data_ov002_022cf16c.players[b&1].rows[data_ov002_022cd3f4.otherslot].fa;
  while(head) {
   struct Node *node=&data_ov002_022cf16c.nodes[head]; head=node->next;
   if(node->kind>=6) {
    int p,s,id,blocked=0;
    p=(u8)node->pair; s=(u8)(node->pair>>8);
    id=data_ov002_022cf16c.players[p&1].rows[s].card.id;
    if(node->kind==13 && !oflag) blocked=1;
    else if(func_0202e340(id) && (node->kind==10 || node->kind==11) && (data_ov002_022cf16c.players[p&1].rows[s].active&~((data_ov002_022cf16c.players[p&1].rows[s].flags>>6)&1)) & ~(((data_ov002_022cf16c.players[p&1].rows[s].flags>>1)|(data_ov002_022cf16c.players[p&1].rows[s].flags>>2))&1)) blocked=1;
    else if(id==0x1989 && ((data_ov002_022cf16c.players[p&1].rows[s].active&~((data_ov002_022cf16c.players[p&1].rows[s].flags>>6)&1)) & ~(((data_ov002_022cf16c.players[p&1].rows[s].flags>>1)|(data_ov002_022cf16c.players[p&1].rows[s].flags>>2))&1))) blocked=1;
    if(blocked) { other->destroy=0;if(apply) func_ov002_021d59cc(p,s,0x15b3,1,0); }
   }
  }
 }
 if(func_ov002_021b9000(a,data_ov002_022cd3f4.slot)) {
  if(func_ov002_021b31b8(b,data_ov002_022cd3f4.otherslot,0x165f,a^1)) mine->f34=1;
  if(other->type==3 && func_ov002_021bae7c(b,0x14b5,-1)) mine->f34=1+(func_ov002_021bae7c(b,0x14b5,data_ov002_022cd3f4.otherslot)>0);
 }
 if(apply && func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0x18cd)) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x18cd,4,0);
 if(apply) {
  if(func_ov002_021b30ac(a,data_ov002_022cd3f4.slot,0x1392) && other->type==1) func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,0x1392,1,0);
  if(func_ov002_021b30ac(b,data_ov002_022cd3f4.otherslot,0x1392) && mine->type==1) func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x1392,1,0);
 }
 }
 if(!data_ov002_022cd3f4.direct && !cached) {
  if(mine->destroy && !flag && mine->id==0x18f1) {
   if(!func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0xfb6)) {
    mine->destroy=0;
    if(apply) { func_ov002_021df62c(a,mine->slot,mine->packed);func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0xfb6,2,0);func_ov002_021d59cc(a,data_ov002_022cd3f4.slot,0x18f1,4,0); }
   } else if(func_ov002_021b3ecc(a,data_ov002_022cd3f4.slot,0x18f1)) mine->destroy=0;
  }
  if(other->destroy && !oflag && other->id==0x18f1) {
   if(apply) {
    if(!func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0xfb6)) {other->destroy=0;func_ov002_021df62c(b,other->slot,other->packed);func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,0xfb6,2,0);func_ov002_021d59cc(b,data_ov002_022cd3f4.otherslot,0x18f1,4,0);}
   } else if(func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,0x18f1)) other->destroy=0;
  }
 }
 if(apply && a!=b && mine->destroy && other->destroy) func_ov002_021b0bdc(17,1);
 if(!mine->destroy) mine->f34=0;
 if(!other->destroy) other->f34=0;
 if(mine->destroy && other->destroy) { if(mine->f34<2) mine->f34=0; if(other->f34<2) other->f34=0; }
 data_ov002_022cd3f4.damage[0].amount=data_ov002_022cd3f4.damage[0].amount>0xffff ? 0xffff : data_ov002_022cd3f4.damage[0].amount;
 data_ov002_022cd3f4.damage[1].amount=data_ov002_022cd3f4.damage[1].amount>0xffff ? 0xffff : data_ov002_022cd3f4.damage[1].amount;
}
