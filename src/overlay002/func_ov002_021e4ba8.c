typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Record {
 u16 id;
 u16 owner:1, index:5, pad2:6, mode:2, toggle:1, spare:1;
 u16 flag0:1, flag1:1, flag2:1, flag3:1, flag4:1, flag5:1, key:9, spare4:1;
 u16 count:8, count_hi:8;
 u16 slots[5]; u16 f12; u32 f14;
};
struct CardBits { u32 id:13, keylo:1, pad:8, keyhi:8, tail:2; };
struct Entry {
 char prefix[0x30];
 u32 id:13, keylo:1, pad:8, keyhi:8, tail:2;
 u16 a4, a6, active, aa; int attached; u32 flags;
};
struct node; struct Node; struct Self; struct Ov002Self2; struct Self02257cfc;
extern struct Game { char pad0[1152]; int f480; int f484; int f488; struct Record *f48c; char pad490[272]; int f5a0; int f5a4; int f5a8; int f5ac; int f5b0; char pad5b4[32]; int f5d4; int f5d8; char pad5dc[172]; int f688; } data_ov002_022ce288;
extern struct Record data_ov002_022ce588[];
struct Pair { u16 owner:1,index:5,rest:10; char pad[22]; };
extern struct Pair data_ov002_022ce58a[];
struct CardSlot { struct CardBits card; u16 a4,a6,active,aa; int attached; u32 flags; };
struct Player { char pad[48]; struct CardSlot cards[12]; struct CardBits hand[60]; char tail[1624]; };
extern struct Player data_ov002_022cf16c[];
#define PLAYER(p) ((char *)data_ov002_022cf16c+((p)&1)*0x868)
#define CARD(p,i) (&FIELD(p,i)->card)
#define FIELD(p,i) (&data_ov002_022cf16c[(p)&1].cards[i])
extern char data_ov002_022cf1a2[];
struct ActiveSlot { u16 active; char pad[18]; };
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern struct Duel {
 char pad0[0xd0]; u32 flags; char padD4[0xc18]; int turn; char padCF0[0x1c]; int fD0C;
} data_ov002_022d016c;
extern struct Choice { char pad[0xb0]; u16 result; } data_ov002_022d0e6c;
extern int data_ov002_022cd73c[];
extern u16 data_ov002_022d0250[];
#define SLOT(p,i) (&((struct CardSlot *)(PLAYER(p)+0x30))[i].card)
#define KEY(e) ((e)->keyhi*2 + (e)->keylo)
#define ACTIVE(e) ((e)->active & ~(((e)->flags>>6)&1) & ~((((e)->flags>>1)|((e)->flags>>2))&1))
#define MARK(r) ((r)->flag2=1, func_ov002_021d8904((r)->owner,(r)->index,(r)->key))
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_0202e234(int x);
extern int func_0202e42c(int x);
extern int func_020310d8(int x);
extern int func_ov002_021b04c8(void);
extern void func_ov002_021b0c54(struct Record *p, int n);
extern void func_ov002_021b1458(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021b1570(int a, int b, void *c, int n);
/* Existing definition says void, but this caller tests the sink return in r0. */
extern int func_ov002_021b30ac(int arg0, int arg1, int arg2);
extern u16 func_ov002_021b3774(int arg0,int arg1,int arg2,int arg3);
extern unsigned short func_ov002_021b3864(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b3ecc(int arg0, int arg1, int arg2);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b9144(int arg0, int arg1);
extern int func_ov002_021b9bd4(int player, int idx);
extern int func_ov002_021b9e00(int arg0, int arg1);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021bae7c(int player, int id, int except);
extern int func_ov002_021bb068(int id);
extern int func_ov002_021bb444(int self, int id);
extern int func_ov002_021bd710(int a, int b);
extern int func_ov002_021c3ae4(int arg0, int arg1);
extern int func_ov002_021c3b60(int player, int arg1);
/* This caller supplies only r0 and r1, unlike the four-argument thunk definition. */
extern int func_ov002_021c8940();
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int func_ov002_021d59cc(int arg0, int arg1, int arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d5b80(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d6434(int player,int index,int active,int card,int extra);
extern int func_ov002_021d6870(int player, int idx, int active, int limit, int self, int other);
extern void func_ov002_021d8904(int player, int idx, int value);
extern void func_ov002_021d91e0(int a, int b, int c);
extern int func_ov002_021de480(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021de598(int arg0, int arg1, int arg2);
extern int func_ov002_021dec2c(int p, int slot, int q, unsigned short v);
extern void func_ov002_021df62c(int arg0, int arg1, int idx);
extern void func_ov002_021df680(int arg0, int arg1);
extern void func_ov002_021df6d4(int arg0, int arg1);
extern int func_ov002_021df938(int side, int amount, int check, int card);
extern void func_ov002_021e05fc(int side,int amount);
extern int func_ov002_021e2b1c(int arg0);
extern void func_ov002_021e2d94(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e2e38(struct Ov002Self2 *self);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
extern int func_ov002_021e381c(unsigned short *p);
struct Card;
extern int func_ov002_021fd928(struct Card *card);
extern int func_ov002_021feb08(struct Self *self);
extern unsigned short func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_0223df38(struct Node *self, int idx, int *out);
extern void func_ov002_0223e080(struct Node *self, int index);
extern void func_ov002_02256f38(int card);
extern int func_ov002_0225702c(void);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern int func_ov002_02257cfc(struct Self02257cfc *self, int arg1);
/* This caller omits the unused third parameter of the forwarding thunk. */
extern int func_ov002_0226b258();
int func_ov002_021e4ba8(void) {
 int current=data_ov002_022ce288.f480-1;
 struct Record *r = &data_ov002_022ce588[current];
 struct Record *prev;
 int i, j, side, index, id, loc;
 if (data_ov002_022ce288.f480>1) prev=r-1; else prev=0;
 switch (data_ov002_022ce288.f5a4) {
 case 0: {
  int player, slot, cardid;
  data_ov002_022ce288.f5d4=0; data_ov002_022ce288.f688=0;
  if (data_ov002_022ce288.f480<2) { data_ov002_022ce288.f5a4+=2; return 1; }
  func_ov002_021e2b1c(0x1e);
  if (data_ov002_022ce288.f480>=3) {
   for (player=0;player<2;player++) {
    for (slot=0;slot<5;slot++) {
     if (FIELD(player,slot)->card.id && FIELD(player,slot)->active && !(((FIELD(player,slot)->flags>>1)|(FIELD(player,slot)->flags>>2))&1)) {
      cardid=func_ov002_021b9ecc(player,slot);
      switch(cardid) {
      case 0x1ae9: case 0x1aea:
       if (!func_ov002_021b3ecc(player,slot,0x1ae0)) func_ov002_021d59cc(player,slot,0x1ae0,3,0);
       break;
      }
     }
    }
   }
  }
  data_ov002_022ce288.f5a4++; return 1;
 }
 case 1: {
  u32 idx=data_ov002_022ce58a[(u32)current].index;
  u32 owner=data_ov002_022ce58a[(u32)current].owner;
  func_ov002_021d479c((u16)((owner?0x8000:0)|0x13),(u16)idx,(u16)(current+1),0);
  data_ov002_022ce288.f5a4++; return 1;
 }
 case 2:
  if (data_ov002_022d016c.fD0C) func_ov002_021b1458(0x13,(u16)current,0,0);
  data_ov002_022ce288.f484=data_ov002_022ce288.f480-1; data_ov002_022ce288.f5a4++;
  /* fall through */
 case 3:
  if (!r->flag2 && func_ov002_021feb08((struct Self *)r)) { MARK(r); }
  data_ov002_022ce288.f5a4++; data_ov002_022ce288.f5ac=0; data_ov002_022ce288.f5b0=0;
  data_ov002_022d0e6c.result=0;
  for (i=0;i<r->count;i++) func_ov002_0223e080((struct Node *)r,i);
  return 1;
 case 4:
  if (r->flag1 || r->flag2) {
   if (r->mode==2 || r->key != KEY(CARD(r->owner,r->index))) { data_ov002_022ce288.f5a4++; return 1; }
  }
  while (data_ov002_022ce288.f5ac<r->count) {
   loc=func_ov002_0223de94((struct node *)r,data_ov002_022ce288.f5ac);
   side=(u8)loc; index=(u8)((u16)loc>>8);
   j=data_ov002_022ce288.f5ac;
   if (index<=4 && func_ov002_0223df38((struct Node *)r,j,&loc)) {
    id=func_ov002_021b9ecc(side,index);
    if (func_ov002_0225764c((int)r,side,index)) {
     if (data_ov002_022ce288.f5b0==0) {
      if (func_0202b878(r->id)==0x16 && func_ov002_021b30ac(side,index,0x1660)) {
       int pair=func_ov002_021b3774(side,index,0x1660,1);
       int slot=((u16)pair>>8)&0xff;
       func_ov002_021df62c((u8)pair,(u8)slot,KEY(CARD((u8)pair,(u8)slot)));
       MARK(r);
       if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,0x1660);
       data_ov002_022ce288.f5a4++; return 1;
      }
      if (func_0202b878(r->id)==0x16 && FIELD(side,index)->active && func_ov002_021c8940(side,index)==15 && func_ov002_021bae7c(side,0x14ca,-1)) {
       func_ov002_021df680(side,0x14ca); MARK(r);
       if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,0x1660);
       data_ov002_022ce288.f5a4++; return 1;
      }
      if (!func_0202e234(r->id) && r->count==1 && FIELD(side,index)->active && func_ov002_021c8940(side,index)==7 && func_ov002_021bb444(side,0x1a07) && !r->flag2) { MARK(r); }
      if (func_0202b878(r->id)==0x16) {
       int pair=func_ov002_021b3864(side,index,0x184b,0);
       if (pair!=0xffff) {
        int i=(u8)((u16)pair>>8);
        func_ov002_021df62c((u8)pair,i,KEY(CARD((u8)pair,i))); MARK(r);
        if (r->index<=10) func_ov002_021d59cc(r->owner,r->index,0x17c2,5,0);
        func_ov002_021e2d94((u8)pair,i,5,1);
       }
      }
      switch (id) {
      case 0x129c: case 0x18bd: {
       if (func_0202b878(r->id)!=0x16 || r->count!=1) break;
       int playerOffset=(side&1)*0x868;
       int slotOffset=index*20;
       if (!((struct Entry *)((char *)data_ov002_022cf16c+playerOffset+slotOffset))->active && !func_ov002_021bd710(side,index)) {
        if (!((struct Entry *)((char *)data_ov002_022cf16c+playerOffset+slotOffset))->a6 || !func_ov002_021b3ecc(0,11,0x12bf)) {
         if (!*(u16 *)(data_ov002_022cf1a2+playerOffset+slotOffset)) func_ov002_021d6870(side,index,0,0,id,0);
         func_ov002_021d6434(side,index,0,0,0);
         r->flag3=r->flag2=r->flag1=1;
         func_ov002_021df62c(side,index,KEY((struct CardBits *)((char *)data_ov002_022cf16c+playerOffset+0x30+slotOffset)));
         func_ov002_021d8904(r->owner,r->index,r->key);
         data_ov002_022ce288.f5a4++; return 1;
        }
       }
       break;
      }
      case 0x14c4: case 0x14c7:
       if (func_0202b878(r->id)==0x16 && ACTIVE(FIELD(side,index))) {
        func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r);
        if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,0x1660);
        data_ov002_022ce288.f5a4++; return 1;
       }
       break;
      case 0x14d5: case 0x14da: case 0x1ab9:
       if (func_0202b878(r->id)==0x17 && ACTIVE(FIELD(side,index))) {
        func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r);
        if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,0x1660);
        data_ov002_022ce288.f5a4++; return 1;
       }
       break;
      case 0x1529:
       if (!func_ov002_021b9bd4(side,index)) break;
      case 0x1534:
       if (!func_0202e234(r->id) && r->mode==0 && ACTIVE(FIELD(side,index))) {
        struct Record tmp={0};
        tmp.id=id; tmp.mode=1; tmp.key=(u16)KEY(CARD(side,index));
        tmp.owner=(u16)side; tmp.index=(u16)index;
        func_ov002_021df62c(side,index,KEY(CARD(side,index)));
        r->flag3=r->flag2=r->flag1=1;
        func_ov002_021d8904(r->owner,r->index,r->key);
        func_ov002_021de598((int)&tmp,r->owner,r->index);
        data_ov002_022ce288.f5a4++; return 1;
       }
       break;
      case 0x1614:
       if (func_0202e234(r->id) && r->count==1 && (r->index<=4 || r->index>10) && ACTIVE(FIELD(side,index)) && !r->flag2) {
        func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x172e:
       if (r->owner!=side) {
        if (!func_0202e234(r->id) || (r->index>=5 && r->index<10)) {
         if (ACTIVE(FIELD(side,index)) && !r->flag2) { func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r); }
        }
       }
       break;
      case 0x1812:
       if (r->owner!=side && func_0202b878(r->id)==0x16 && ACTIVE(FIELD(side,index)) && !r->flag2) {
        func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x1a1d:
       if (r->count==1 && (!func_0202e234(r->id) || (r->index>=5 && r->index<10)) && FIELD(side,index)->attached==0x1a2f && ACTIVE(FIELD(side,index)) && !r->flag2) {
        func_ov002_021df62c(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x168c: case 0x168d: case 0x168f: case 0x1690: case 0x1691: case 0x1692:
       if (ACTIVE(FIELD(side,index)) && r->owner!=side) {
        if (data_ov002_022d0e6c.result==0) {
         func_ov002_021df62c(side,index,KEY(CARD(side,index)));
         func_ov002_0226b258(side,index); return 1;
        }
        if (func_ov002_021b9144(id,data_ov002_022d0e6c.result)) {
         MARK(r);
         if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,id);
         data_ov002_022ce288.f5a4++; return 1;
        }
        data_ov002_022d0e6c.result=0;
       }
       break;
      }
      if (r->owner!=side && func_0202e42c(id) && FIELD(side,index)->active && func_ov002_021bae7c(side,0x168e,-1)) {
       func_ov002_021df6d4(side,id); data_ov002_022ce288.f5b0++; return 1;
      }
     } else {
      if (data_ov002_022ce288.f5b0<=func_ov002_021bae7c(side,0x168e,-1)) {
       if (!data_ov002_022d0e6c.result) { func_ov002_0226b258(side,index); return 1; }
       if (func_ov002_021b9144(0x168e,data_ov002_022d0e6c.result)) {
        MARK(r);
        if (r->index<=10) func_ov002_021de480(r->owner,r->index,r->owner!=side,id);
        data_ov002_022ce288.f5a4++; return 1;
       }
       data_ov002_022d0e6c.result=0; data_ov002_022ce288.f5b0++; return 1;
      }
     }
    }
   } else if (index==14 && !r->flag2 && func_ov002_021bb068(0x17b9)) {
    func_ov002_021df680(-1,0x17b9); MARK(r);
   }
   data_ov002_022ce288.f5ac++; data_ov002_022ce288.f5b0=0;
  }
  data_ov002_022ce288.f5a4++; return 1;
 case 5:
  data_ov002_022ce288.f48c=r; data_ov002_022ce288.f5a8=0x80; data_ov002_022ce288.f5ac=0; data_ov002_022ce288.f5b0=0;
  if (func_ov002_021e2e38((struct Ov002Self2 *)r)) {
   func_ov002_021b1570(0x18,data_ov002_022ce288.f480-1,r,0x18);
  } else {
   if (!r->flag1) {
    if (!func_0202e234(r->id) && data_ov002_022cd73c[1]==(r->owner^r->toggle)) data_ov002_022d0250[r->key*2]|=0x8000;
    func_ov002_021b0c54(r,data_ov002_022ce288.f480-1);
   }
   if (!func_ov002_021fd928((struct Card *)r)) { data_ov002_022ce288.f5a8=0; data_ov002_022ce288.f5a4=7; return 1; }
  }
  data_ov002_022ce288.f5a4++; return 1;
 case 6:
  if (!func_ov002_021e2e38((struct Ov002Self2 *)r)) data_ov002_022ce288.f5a8=func_ov002_02257cfc((struct Self02257cfc *)r,(int)prev);
  if (!data_ov002_022ce288.f5a8) data_ov002_022ce288.f5a4++;
  return 1;
 case 7: {
  int p,i,j,n;
  if (r->index<=10 && KEY(SLOT(r->owner,r->index))==r->key && ((struct ActiveSlot *)(data_ov002_022cf1a4+(r->owner&1)*0x868))[r->index].active && func_ov002_021e381c((u16 *)r))
   func_ov002_021e2d94(r->owner,r->index,3,1);
  if (!r->flag1 && !r->mode) {
   for (int s=0;s<2;s++) {
    int p,i,id;
    p=data_ov002_022d016c.turn^s;
    for (i=0;i<=10;i++) {
     id=func_ov002_021b9ecc(p,i);
     if (!id || !ACTIVE(FIELD(p,i)) || !func_ov002_021b3fd8(p,i,0x161a,r->key)) continue;
     if (func_0202e234(id)) { if (i<5) { /* monster slot */ } else continue; }
     else { if (i<=4) continue; }
     switch (id) {
     case 0x15fe:
      func_ov002_021df62c(p,i,KEY(&FIELD(p,i)->card)); func_ov002_021e05fc(p,0x1f4); break;
     case 0x1520:
      func_ov002_021df62c(p,i,KEY(&FIELD(p,i)->card)); func_ov002_021d59cc(p,i,(u16)id,2,0xc8); break;
     case 0x184f: case 0x171d:
      func_ov002_021df62c(p,i,KEY(&FIELD(p,i)->card)); func_ov002_021df938(r->owner,0x3e8,r->owner!=p,id); break;
     case 0x1964:
      if (p==r->owner) { func_ov002_021df62c(p,i,KEY(&FIELD(p,i)->card)); func_ov002_021df938(1-p,0x190,1,id); }
      break;
     case 0x1982:
      func_ov002_021df62c(p,i,KEY(&FIELD(p,i)->card)); func_ov002_021df938(1-p,0x3e8,1,id); break;
     case 0x16bb:
      func_ov002_021e30b4((((u32)p<<31)&0x80000000)|(((p!=r->owner)<<24)&0x1000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break;
     case 0x1a22: case 0x1a26: case 0x1a37:
      func_ov002_021e30b4((((u32)p<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break;
     default:
      n=func_ov002_021b9e00(p,i);
      if (n<func_020310d8(id)) {
       func_ov002_021d91e0(p,i,1);
       if (func_ov002_021b9ecc(p,i)==0x16de && func_ov002_021b9e00(p,i)+1==4) func_ov002_021d59cc(p,i,0x16de,3,r->owner);
      }
      break;
     }
    }
   }
  }
  if (!r->flag1 && (!r->flag5 || r[1].id!=0x1975) && r->count) {
   for (int s=0;s<2;s++) {
    int p,i,id;
    p=data_ov002_022d016c.turn^s;
    for (i=0;i<=4;i++) {
     if (FIELD(p,i)->card.id && ACTIVE(FIELD(p,i)) && func_ov002_021b3fd8(p,i,0x1596,r->key)) func_ov002_021d59cc(p,i,0x1598,2,0);
    }
   }
  }
  if (!r->flag1 && r->index<=10 && !r->mode && func_ov002_021b3fd8(r->owner,11,0x1379,r->key)) {
   func_ov002_021df6d4(r->owner,0x1379); func_ov002_021df938(r->owner,0x7d0,0,0x1379);
  }
  func_ov002_02256f38(r->id);
  if (func_0202b8c0(r->id)==1 && prev && prev->owner!=r->owner && prev->flag1 && !(data_ov002_022d016c.flags&1) && func_ov002_021c3ae4(r->owner,0x190a)) {
   p=r->owner; i=func_ov002_021c3b60(p,0x190a); j=func_ov002_021c3b60(p,0x190a);
   func_ov002_021e30b4((((u32)p<<31)&0x80000000)|0x50190a,(u16)(data_ov002_022cf16c[p&1].hand[j].keyhi*2+data_ov002_022cf16c[(u32)p&1].hand[i].keylo),prev->id);
  }
  if (func_0202b8c0(r->id)==1 && !r->flag1 && !(data_ov002_022d016c.flags&1) && func_ov002_021c3ae4(r->owner,0x1a28)) {
   p=r->owner; i=func_ov002_021c3b60(p,0x1a28); j=func_ov002_021c3b60(p,0x1a28);
   func_ov002_021e30b4((((u32)p<<31)&0x80000000)|0x501a28,(u16)(data_ov002_022cf16c[p&1].hand[j].keyhi*2+data_ov002_022cf16c[(u32)p&1].hand[i].keylo),0);
  }
  if (r->flag1) {
   switch (r->id) {
   case 0x12d2: case 0x12de: case 0x1710: case 0x1973: case 0x1af7:
    func_ov002_021d5b80(r->owner,11,r->id,0); break;
   }
  }
  data_ov002_022ce288.f5a4=100; return 1;
 }
 case 100:
  if (r->index<=10 && ((*(u32 *)(data_ov002_022cf1ac+(r->owner&1)*0x868+r->index*20)>>1)&1)) {
   func_ov002_021d479c((u16)((r->owner?0x8000:0)|0x39),r->index,0,0); return 1;
  }
  if (func_ov002_0225702c()) return 1;
  data_ov002_022ce288.f5a4++; return 1;
 case 101:
  func_ov002_021b04c8();
  if (--data_ov002_022ce288.f480) { data_ov002_022ce288.f5a4=1; return 1; }
  data_ov002_022ce288.f5a4++;
  /* fall through */
 case 102: {
  data_ov002_022ce288.f5d8=1;
  for (index=data_ov002_022ce288.f488-1;index>=0;index--) {
   r=&data_ov002_022ce588[index];
   if (r->index<=10) {
    if (FIELD(r->owner,r->index)->card.id && FIELD(r->owner,r->index)->active && ((FIELD(r->owner,r->index)->flags>>3)&1)) func_ov002_021dec2c(r->owner,r->index,0,0);
   }
  }
  for (int s=0;s<2;s++) {
   int p,i,id;
   p=data_ov002_022d016c.turn^s;
   for (i=0;i<5;i++) {
    if (FIELD(p,i)->card.id && FIELD(p,i)->active && !(((FIELD(p,i)->flags>>1)|(FIELD(p,i)->flags>>2))&1) && func_ov002_021b3ecc(p,i,0x1ae0)) {
     id=func_ov002_021b9ecc(p,i);
     switch(id) { case 0x1ae0: case 0x1ae9: case 0x1aea: func_ov002_021e30b4((((u32)p<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break; }
    }
   }
  }
  for (side=0;side<2;side++) {
   for (index=0;index<=10;index++) {
    if (FIELD(side,index)->card.id) {
     id=func_ov002_021b9ecc(side,index);
     if (id==0x1596 || id==0x1598) func_ov002_021d5b80(side,index,0x1596,1);
     func_ov002_021d5b80(side,index,0x161a,1);
     func_ov002_021d5b80(side,index,0x1518,1);
     func_ov002_021d5b80(side,index,0x1ae0,1);
    }
   }
  }
  data_ov002_022ce288.f5a4++; return 1;
 }
 case 103:
  if (func_ov002_0225702c()) return 1;
  data_ov002_022ce288.f5d8=0; data_ov002_022ce288.f5a4++; return 1;
 default:
  data_ov002_022ce288.f5a0=0; return 1;
 }
}
