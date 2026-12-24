#include "../game/ov002_selection.h"

struct Card { u32 id:13,side:1,pad:8,index:8,rest:2; char pad4[4]; u16 enabled; char padA[6]; u32 status; };
struct Player { char pad[0x30]; struct Card cards[105]; char tail[4]; };
struct Slot { u16 value; char pad[18]; };
struct Values { struct Slot slots[107]; char tail[12]; };
struct Global { char pad[0xcec]; int side; };
struct Queue { char pad[0x5cc]; int active; };
struct Other { char pad[0x300]; u32 p:1,skip:1,rest:30; };
typedef struct {u32 index:9,side:1,slot:4,kind:1,flag:1,a:1,b:1,distinct:2,rest:12;} Event;
extern int data_ov002_022cd65c[];
extern struct Other data_ov002_022cd888;
extern struct Queue data_ov002_022ce1a8;
extern struct Global data_ov002_022d008c;
extern struct Player data_ov002_022cf08c[];
extern struct Values data_ov002_022cf0c4[],data_ov002_022cf0c2[];
extern int func_0202df24(int,int);
extern void func_ov002_021b1378(int,int,int,int);
extern int func_ov002_021b3db4(int,int,int,int);
extern int func_ov002_021babc8(int,int,int);
extern int func_ov002_021bac78(int,int);
extern int func_ov002_021c1c48(int,int,int);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_021c8860(int player, int slot);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d5a90(int,int,int,int);
extern void func_ov002_021d8fd0(int,int,int);
extern void func_ov002_021d900c(int,int,u32);
extern int func_ov002_021de390(int,int,int,int);
extern void func_ov002_021df53c(int,int,int);
extern void func_ov002_021df5e4(int,int);
extern int func_ov002_021df848(int,int,int,int);
extern void func_ov002_021e2ae4(void);
/* The original supplies no argument to this definition's unused parameter. */
extern void func_ov002_021e2b6c();
extern void func_ov002_021e2ca4(int,int,int,int);
extern int func_ov002_021e2fc4(int,int,int);
extern void func_ov002_02244efc(int,u32);
extern void func_ov002_02253a84(int);
extern int func_ov002_02275dcc(void);
extern int func_ov002_02276ac8(void);
extern int func_ov002_02277d5c(void);
extern int func_ov002_02278690(void);
extern int func_ov002_022795fc(void);
#define S (*state)
#define CARD(p,s) (data_ov002_022cf08c[(p)&1].cards[s])
#define INDEX(c) ((c).side+(c).index*2)
static inline u32 PACK(u32 p,u32 s,u32 m,u16 id) {
 return ((p<<31)&0x80000000) | ((m<<25)&0x7e000000) | 0x200000 | ((s<<16)&0x1f0000) | id;
}
int func_ov002_02279a94(void) {
 Ov002Selection *state=&data_ov002_022cd220;
 int mode;
 int id;
 int enabled;
 int row;
 Event event;
 if(data_ov002_022cd220.flag0) {
  if(func_ov002_02275dcc()) data_ov002_022cd220.flag0=0;
  return 1;
 }
 if(data_ov002_022cd220.flag6) {
  if(data_ov002_022cd220.flag7 && S.player==(data_ov002_022cd65c[1]^1)) {
   if(!data_ov002_022cd888.skip) return 1;
  } else {
   switch(data_ov002_022cd220.state) {
   case 1: if(!func_ov002_02276ac8()) return 1; break;
   case 2: if(!func_ov002_02277d5c()) return 1; break;
   case 3: if(!func_ov002_02278690()) return 1; break;
   case 4: if(!func_ov002_022795fc()) return 1; break;
   }
   row=S.slot*20;
   id=CARD(S.player,S.slot).id;
   if(id) {
    int flags;
    enabled=*(u16 *)((char *)data_ov002_022cf0c4+(S.player&1)*0x868+row);
    flags=S.flags;
    event.side=S.player;
    event.slot=S.slot;
    event.flag=S.active;
    event.kind=S.mode;
    event.index=INDEX(CARD(S.player,S.slot));
    event.a=(flags&0x10)>0;
    event.b=(flags&1)>0;
    event.distinct=S.distinct;
    switch(data_ov002_022cd220.state) {
    case 1: mode=S.active?6:9; break;
    case 2: mode=7; break;
    default: mode=8; break;
    }
    if(flags&0x20) {
     int p=CARD(S.player,S.slot).side;
     int i;
     for(i=5;i<10;i++) {
      struct Card *c=data_ov002_022cf08c[p&1].cards+i;
      if(c->id==0x1403 && CARD(p,i).enabled) {
       if(data_ov002_022ce1a8.active) func_ov002_021d8fd0(p,i,event.index);
       else func_ov002_021e2fc4(PACK(p,i,mode,c->id),(u16)INDEX(*c),*(u32 *)&event);
      }
     }
    }
    if(enabled) {
     if(mode==8) {
      if(S.card==0x1744) func_ov002_021e2ca4(S.player,S.slot,5,1);
      if(func_ov002_021c8860(S.player,S.slot)==2) {
       int p,i,j;
       for(j=0;j<2;j++) {
        p=data_ov002_022d008c.side^j;
        for(i=0;i<=4;i++) {
         if(func_ov002_021babc8(p,i,0x1744) && !((CARD(p,i).status>>5)&1)) {
          if(func_ov002_021e2fc4(PACK(p,i,mode,0x1744),(u16)INDEX(CARD(p,i)),*(u32 *)&event))
           func_ov002_021e2ca4(p,i,5,1);
         }
        }
       }
      }
      if(func_ov002_021c8860(S.player,S.slot)==7) func_ov002_02253a84(0x1a51);
     }
     if(!func_ov002_021c1c48(S.player,S.slot,0) && !data_ov002_022cf0c2[S.player&1].slots[S.slot].value) {
      int p,i,j;
      for(j=0;j<2;j++) {
       p=data_ov002_022d008c.side^j;
       for(i=5;i<10;i++) {
        if(func_ov002_021babc8(p,i,0x16d0))
         func_ov002_021e2fc4(PACK(p,i,mode,0x16d0),(u16)INDEX(CARD(p,i)),*(u32 *)&event);
       }
      }
     }
     if(mode==6 || mode==8) {
      if(func_0202df24(S.card,0xfe4) || func_0202df24(S.card,0xfe5)) {
       int i;
       for(i=0;i<2;i++) {
        int p=data_ov002_022d008c.side^i;
        if(func_ov002_021babc8(p,10,0x183f)) func_ov002_021d900c(p,10,1<<((event.side^event.a)*16));
       }
      }
     }
     if(func_ov002_021bac78(S.player,S.slot)) {
      switch(id) {
      case 0x1298: case 0x12bb: case 0x14b4: case 0x14bb: case 0x157b:
      case 0x1586: case 0x1612: case 0x163f: case 0x18f9: case 0x19c2:
       func_ov002_021e2fc4(PACK(S.player,S.slot,mode,S.card),(u16)event.index,*(u32 *)&event);
       break;
      }
     }
     if(id==0x1a1f) func_ov002_021d58dc(S.player,S.slot,(u16)S.card,5,0);
     if(mode!=7) {
      int j,i;
      for(j=0;j<2;j++) {
       int p=data_ov002_022d008c.side^j;
       for(i=0;i<=4;i++) {
        if(func_ov002_021babc8(p,i,0x1398))
         func_ov002_021e2fc4(PACK(p,i,mode,0x1398),(u16)INDEX(CARD(p,i)),*(u32 *)&event);
       }
      }
     }
     if(mode!=8) {
      int i;
      for(i=0;i<=4;i++) {
       if(func_ov002_021babc8(1-S.player,i,0x1387))
        func_ov002_021e2fc4(PACK(1-S.player,i,mode,0x1387),(u16)INDEX(CARD(1-S.player,i)),*(u32 *)&event);
      }
     }
     if(mode==6) {
      int i;
      for(i=0;i<=4;i++) {
       if(func_ov002_021babc8(1-S.player,i,0x19a5))
        func_ov002_021e2fc4(PACK(1-S.player,i,mode,0x19a5),(u16)INDEX(CARD(1-S.player,i)),*(u32 *)&event);
      }
     }
    }
    func_ov002_02244efc((u16)mode,*(u32 *)&event);
    if(enabled && mode==6) {
     if(data_ov002_022d008c.side==S.player) {
      int level=func_ov002_021c8400(S.player,S.slot);
      int count=func_ov002_021b3db4(S.player,11,0x17b0,level+1);
      if(count) {
       int i;
       func_ov002_021df5e4(S.player,0x17b0);
       func_ov002_021e2ae4();
       for(i=0;i<count;i++) func_ov002_021df848(1-S.player,(level+1)*500,1,0x17b0);
       func_ov002_021e2b6c();
      }
      func_ov002_021d5a90(S.player,11,0x17b0,1);
     }
     if(id==0x133d || id==0x13e8) {
      func_ov002_021df53c(S.player,S.slot,S.index);
      func_ov002_021e2ae4();
      func_ov002_021de390(S.player,S.slot,0,0);
      func_ov002_021e2b6c();
     }
    }
   }
   if(data_ov002_022cd220.flag7 && S.player==data_ov002_022cd65c[1]) func_ov002_021b1378(0x17,0,0,0);
  }
  data_ov002_022cd220.flag6=0;
  return 1;
 }
 return 0;
}
