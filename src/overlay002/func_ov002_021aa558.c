typedef unsigned short u16;
typedef unsigned int u32;
struct Stats { int id, type, f8, flags, attr, atk, def, baseatk, basedef, f24, f28; };
struct Summary { int player, slot, mode, packed, id, f14, f18, f1c, f20, type, attr, f2c, f30, f34; };
struct State { int player, other, direct, f0c, f10, f14, f18, slot, otherslot; int pad24[2]; struct Summary result[2]; struct { int value; int pad[4]; } status[2]; };
struct Card { unsigned id:13; unsigned side:1; unsigned rest:8; unsigned x:8; unsigned top:2; };
struct Row { struct Card card; u16 f4, f6; int f8, fc; u32 flags; };
struct Player { int lp; char pad[44]; struct Row rows[5]; char tail[2004]; };
struct Row16 { u16 v; char pad[18]; };
struct Side16 { struct Row16 rows[107]; char tail[12]; };
struct Row32 { u32 v; char pad[16]; };
struct Side32 { struct Row32 rows[107]; char tail[12]; };
struct Node { u16 id; u16 kind:4; u16 rest:12; u16 value, next; };
struct Cache { struct Stats stats[5]; };
extern struct State data_ov002_022cd3f4;
extern struct Summary data_ov002_022cd420[];
extern char data_ov002_022cd524[];
extern int data_ov002_022cd73c[];
extern struct Player data_ov002_022cf16c[];
extern struct Side16 data_ov002_022cf1a4[], data_ov002_022cf1a6[];
extern struct Side32 data_ov002_022cf1a8[], data_ov002_022cf1ac[];
extern char data_ov002_022d016c[];
extern struct Node data_ov002_022d0650[];
extern int func_0202eac8(int);
extern int func_0202ed90(int);
extern int func_0202f46c(int);
extern void func_ov002_021aa4a0(unsigned,int,int,int);
extern int func_ov002_021b0bdc(void *,int);
/* Existing C types these forwarding functions void, but this caller consumes r0. */
extern int func_ov002_021b3014(int,int,int);
extern int func_ov002_021b30ac(int,int,int);
extern int func_ov002_021b314c(int,int,int);
extern int func_ov002_021b3ecc(int,int,int);
extern int func_ov002_021b3fd8(int,int,int,int);
extern int func_ov002_021b4270(int,int,int);
/* This caller supplies only the two live arguments to the four-argument thunk. */
extern int func_ov002_021b9ea4();
extern int func_ov002_021ba034(int,int);
extern int func_ov002_021baca8(int,int,int);
extern int func_ov002_021bae7c(int,int,int);
extern int func_ov002_021bb068(int);
extern int func_ov002_021bb264(int,int,int);
extern int func_ov002_021bbf50(int);
extern int func_ov002_021c1ad0(int,int);
extern int func_ov002_021c2568(void);
extern int func_ov002_021c3a6c(int,int);
extern void func_ov002_021c4c9c(int,int,struct Stats *);
extern void func_ov002_021df62c(int,int,int);
extern int func_ov002_0225a978(int,int);
struct Pair { int attacker, defender; };
void func_ov002_021aa558(int apply,int cached) {
 struct Stats stats[2];
 int b;
 int a=data_ov002_022cd3f4.player;
 struct Summary *mine=&data_ov002_022cd420[a];
 struct Summary *other=&data_ov002_022cd420[1-a];
 b=data_ov002_022cd3f4.other;
 struct Pair halves;
 int i,p,s,id;
 int multiplier,boost,onone;
 int bonus,defbonus,totalhalf,basehalf,noadd;
 int sign,obasehalf,ototalhalf,obonus,odefbonus;
 u32 flags,h;
 unsigned head;
 struct Node *node;
 struct Summary *out=data_ov002_022cd420;
 struct Stats *st=stats;
 for(i=0;i<2;i++) {
  p=i==a ? data_ov002_022cd3f4.player : data_ov002_022cd3f4.other;
  s=i==a ? data_ov002_022cd3f4.slot : data_ov002_022cd3f4.otherslot;
  if(cached) { *st=*(struct Stats *)(data_ov002_022cd524+p*0xdc+s*0x2c+0x14); id=st->id; }
  else { func_ov002_021c4c9c(p,s,st); id=func_ov002_021ba034(p,s); }
  out->player=p;
  out->slot=s;
  out->mode=data_ov002_022cf16c[p&1].rows[s].f6;
  out->packed=data_ov002_022cf16c[p&1].rows[s].card.x*2+data_ov002_022cf16c[p&1].rows[s].card.side;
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
  data_ov002_022cd3f4.status[i].value=0;
  st++; out++;
 }
 if(data_ov002_022cd3f4.direct) { other->id=0;other->f1c=0;other->f20=0; }
 bonus=0; defbonus=0;
 basehalf=func_ov002_021b3014(a,data_ov002_022cd3f4.slot,0x1381);
 totalhalf=func_ov002_021bae7c(1-a,0x1905,-1);
 totalhalf+=func_ov002_021bae7c(a,0x1905,data_ov002_022cd3f4.slot);
 halves.attacker=basehalf+totalhalf;
 noadd=0;
 if((stats[a].type==4 || (stats[a].flags&16)) ? 1 : 0) {
  if(func_ov002_021bb068(0x1951)) noadd=1;
 }
 if(func_ov002_021baca8(a,data_ov002_022cd3f4.slot,0x1955)) {
  if(func_ov002_021bbf50(1-a)==2) halves.attacker--;
 }
 flags=data_ov002_022cf1ac[a&1].rows[data_ov002_022cd3f4.slot].v;
 h=data_ov002_022cf1a4[a&1].rows[data_ov002_022cd3f4.slot].v;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
  switch(mine->id) {
  case 0x13a7: if(cached && data_ov002_022cf16c[a&1].lp>2000) bonus+=3000; break;
  case 0x14d7: if(cached) bonus+=func_ov002_021c3a6c(a,1)*1000; break;
  case 0x13aa: if(!data_ov002_022cd3f4.direct && cached && other->type==15) {bonus+=2000;defbonus+=2000;} break;
  case 0x14cc: if(!data_ov002_022cd3f4.direct && cached && other->type && other->type==data_ov002_022cf1a8[a&1].rows[data_ov002_022cd3f4.slot].v) bonus+=1000; break;
  case 0x1643: if(!data_ov002_022cd3f4.direct) bonus+=stats[1-a].baseatk; break;
  case 0x1956: if(mine->mode) {halves.attacker++;stats[a].atk/=2;} break;
  case 0x1aaf: if(func_ov002_021b3ecc(a,11,mine->id)) {halves.attacker++;stats[a].atk/=2;} break;
  }
  if(cached && !(*(u32 *)(data_ov002_022d016c+0xd0)&1)) {
   int n=func_ov002_0225a978(mine->id,1);
   if(n!=-1 && n) bonus+=n;
  }
 }
 if(func_ov002_021b3ecc(a,11,0x1846)) bonus+=func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x1846)*1500;
 if(!data_ov002_022cd3f4.direct && func_0202f46c(other->id)) {
  int n=func_ov002_021b9ea4(a,data_ov002_022cd3f4.slot);
  n=n*func_ov002_021c2568()*300;
  bonus-=n;defbonus-=n;
 }
 head=data_ov002_022cf1a6[a&1].rows[data_ov002_022cd3f4.slot].v;
 if(head) do {
  int kind;
  node=&data_ov002_022d0650[head];
  kind=node->id;head=node->next;
  switch(kind) {
  case 0x1119: if(node->kind==4) {stats[a].atk=0;bonus=0;} break;
  case 0x13a7: if(node->value==1) bonus+=3000; break;
  case 0x13aa: bonus+=2000;defbonus+=2000;break;
  case 0x14cc: bonus+=1000;break;
  case 0x152d: stats[a].atk=2400;noadd=1;break;
  }
 }while(head);
 if(func_ov002_021b3ecc(0,11,0x1257)) {bonus=-bonus;defbonus=-defbonus;}
 for(i=0;i< -halves.attacker;i++) bonus<<=1;
 for(i=0;i<halves.attacker;i++) bonus=(bonus+1)>>1;
 for(i=0;i<totalhalf;i++) defbonus=(defbonus+1)>>1;
 if(noadd) bonus=0;
 stats[a].atk+=bonus;stats[a].def+=defbonus;
 if(!data_ov002_022cd3f4.direct) {
  obonus=0; odefbonus=0;
  sign=func_ov002_021b3ecc(0,11,0x1257) ? -1:1;
  obasehalf=func_ov002_021b3014(b,data_ov002_022cd3f4.otherslot,0x1381);
  ototalhalf=func_ov002_021bae7c(1-b,0x1905,-1);
  ototalhalf+=func_ov002_021bae7c(b,0x1905,data_ov002_022cd3f4.otherslot);
  halves.defender=obasehalf+ototalhalf;
  onone=0;
  if(stats[a].type==4 || (stats[a].flags&16)) {
   if(func_ov002_021bb068(0x1951)) onone=1;
  }
  if(func_ov002_021baca8(b,data_ov002_022cd3f4.otherslot,0x1955)) {
   if(func_ov002_021bbf50(1-b)==2) halves.defender--;
  }
  flags=data_ov002_022cf1ac[b&1].rows[data_ov002_022cd3f4.otherslot].v;
  h=data_ov002_022cf1a4[b&1].rows[data_ov002_022cd3f4.otherslot].v;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
   switch(other->id) {
   case 0x13a7: if((cached && data_ov002_022cf16c[b&1].lp>2000) || func_ov002_021b3fd8(b,data_ov002_022cd3f4.otherslot,other->id,1)) obonus+=3000;break;
   case 0x13aa: if((cached && mine->type==15) || func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,other->id)) {obonus+=2000;odefbonus+=2000;}break;
   case 0x14cc: if((cached && mine->type && mine->type==data_ov002_022cf1a8[b&1].rows[data_ov002_022cd3f4.otherslot].v) || func_ov002_021b3ecc(b,data_ov002_022cd3f4.otherslot,other->id)) obonus+=1000;break;
   case 0x1643: if(!data_ov002_022cd3f4.direct) obonus+=stats[a].baseatk;break;
   case 0x1a78: if(cached) other->mode=1;break;
   }
   if(cached && !(*(u32 *)(data_ov002_022d016c+0xd0)&1)) {
    int n=func_ov002_0225a978(other->id,0);
    if(n!=-1 && n) {
     switch(other->id) {
     case 0x10c6: ototalhalf++;break;
     case 0x1621: stats[a].atk+=200-stats[a].baseatk;break;
     default: obonus+=n;break;
     }
    }
   }
  }
  obonus+=func_ov002_021b4270(b,data_ov002_022cd3f4.otherslot,0x1853);
  if(func_0202f46c(mine->id)) {
   int n=func_ov002_021b9ea4(b,data_ov002_022cd3f4.otherslot);
   n=n*func_ov002_021c2568()*300;
   obonus-=n;odefbonus-=n;
  }
  for(i=0;i< -halves.defender;i++) obonus<<=1;
  for(i=0;i<halves.defender;i++) obonus=(obonus+1)>>1;
  for(i=0;i<ototalhalf;i++) odefbonus=(odefbonus+1)>>1;
  if(onone) obonus=0;
  stats[1-a].atk+=sign*obonus;stats[1-a].def+=sign*odefbonus;
  multiplier=func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x1238);
  multiplier+=func_ov002_021baca8(a,data_ov002_022cd3f4.slot,0x1ac8);
  boost=0;
  {
   int n=multiplier*((stats[1-a].atk+1)>>1);
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].atk+=n;
  }
  if(apply>1) {
   head=data_ov002_022cf1a6[a&1].rows[data_ov002_022cd3f4.slot].v;
   if(head) do {
    node=&data_ov002_022d0650[head];head=node->next;
    if(node->kind==10) {
     int lo=node->id&255,hi=(node->id>>8)&255;
     if(func_ov002_021baca8(lo,hi,0x1238)) {
      func_ov002_021df62c(lo,hi,data_ov002_022cf16c[lo&1].rows[hi].card.x*2+data_ov002_022cf16c[lo&1].rows[hi].card.side);
     }
    }
   }while(head);
  }
  if(func_0202eac8(mine->id)) {
   int n=func_ov002_021c1ad0(a,data_ov002_022cd3f4.slot);
   if(func_ov002_021bb264(0x18ff,a,n)) boost=1;
  }
  if(func_0202ed90(mine->id)) {
   int n=func_ov002_021c1ad0(a,data_ov002_022cd3f4.slot);
   if(func_ov002_021bb264(0x1a66,a,n)) boost=1;
  }
  if(boost && stats[a].atk<stats[1-a].atk) {
   int n=1000;
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].atk+=sign*n;boost=0;
  }
  {
   int n=func_ov002_021b30ac(b,data_ov002_022cd3f4.otherslot,0x159e);
   if(n) {
    if(stats[1-a].atk>1000) {
     if(apply) func_ov002_021aa4a0(b,data_ov002_022cd3f4.otherslot,0x159e,1);
    } else if((mine->mode ? stats[a].def:stats[a].atk)>=2500) {
     if(n>1 && apply) func_ov002_021aa4a0(b,data_ov002_022cd3f4.otherslot,0x159e,0);
     if(func_ov002_021b314c(b,data_ov002_022cd3f4.otherslot,0x159e)) {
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
   int n=func_ov002_021b30ac(a,data_ov002_022cd3f4.slot,0x159e);
   if(n) {
    if(stats[a].atk>1000) {
     if(apply) func_ov002_021aa4a0(a,data_ov002_022cd3f4.slot,0x159e,1);
    } else if((other->mode ? stats[1-a].def:stats[1-a].atk)>=2500) {
     if(n>1 && apply) func_ov002_021aa4a0(a,data_ov002_022cd3f4.slot,0x159e,0);
     if(func_ov002_021b314c(a,data_ov002_022cd3f4.slot,0x159e)) {
      n=2500;
      for(i=0;i< -halves.attacker;i++) n<<=1;
      for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
      stats[a].atk+=sign*n;
     }
    }
   }
  }
 }
 if(stats[a].atk>=1300 && apply) func_ov002_021aa4a0(a,data_ov002_022cd3f4.slot,0x150a,1);
 if(!data_ov002_022cd3f4.direct && stats[1-a].atk>=1300 && apply) func_ov002_021aa4a0(b,data_ov002_022cd3f4.otherslot,0x150a,1);
 for(i=0;i<2;i++) {
  data_ov002_022cd3f4.result[i].f14=stats[i].baseatk<0 ? 0:stats[i].baseatk;
  data_ov002_022cd3f4.result[i].f18=stats[i].basedef<0 ? 0:stats[i].basedef;
  data_ov002_022cd3f4.result[i].f1c=stats[i].atk<0 ? 0:stats[i].atk;
  data_ov002_022cd3f4.result[i].f20=stats[i].def<0 ? 0:stats[i].def;
  if(apply && !cached && data_ov002_022cd73c[1]==data_ov002_022cd3f4.result[i].player) func_ov002_021b0bdc(0,stats[i].atk);
 }
}