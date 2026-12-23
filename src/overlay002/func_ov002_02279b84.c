typedef unsigned int u32;
typedef unsigned short u16;
struct State {
 u32 side:1,slot:4,flag:1,kind:2,id:15,high:9;
 u16 flags,code; unsigned char count,distinct; char pad[12];
 u16 busy:1,p1:5,ready:1,notify:1,mode:3,rest:5;
};
struct Card { u32 id:13,side:1,pad:8,index:8,rest:2; char pad4[4]; u16 enabled; char padA[6]; u32 status; };
struct Player { char pad[0x30]; struct Card cards[105]; char tail[4]; };
struct Slot { u16 value; char pad[18]; };
struct Values { struct Slot slots[107]; char tail[12]; };
struct Global { char pad[0xcec]; int side; };
struct Queue { char pad[0x5cc]; int active; };
struct Other { char pad[0x300]; u32 p:1,skip:1,rest:30; };
typedef struct {u32 index:9,side:1,slot:4,kind:1,flag:1,a:1,b:1,distinct:2,rest:12;} Event;
extern struct State data_ov002_022cd300;
extern int data_ov002_022cd73c[];
extern struct Other data_ov002_022cd968;
extern struct Queue data_ov002_022ce288;
extern struct Global data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[];
extern struct Values data_ov002_022cf1a4[],data_ov002_022cf1a2[];
extern int func_0202df78(int,int);
extern void func_ov002_021b1458(int,int,int,int);
extern int func_ov002_021b3e94(int,int,int,int);
extern int func_ov002_021baca8(int,int,int);
extern int func_ov002_021bad58(int,int);
extern int func_ov002_021c1d28(int,int,int);
/* The original supplies only two arguments to these four-parameter thunks. */
extern int func_ov002_021c84e0();
extern int func_ov002_021c8940(int player, int slot);
extern int func_ov002_021d59cc(int,int,int,int,u16);
extern void func_ov002_021d5b80(int,int,int,int);
extern int func_ov002_021d90c0(int,int,int);
extern void func_ov002_021d90fc(int,int,u32);
extern int func_ov002_021de480(int,int,int,int);
extern void func_ov002_021df62c(int,int,int);
extern void func_ov002_021df6d4(int,int);
extern int func_ov002_021df938(int,int,int,int);
extern void func_ov002_021e2bd4(void);
/* The original supplies no argument to this definition's unused parameter. */
extern void func_ov002_021e2c5c();
extern void func_ov002_021e2d94(int,int,int,int);
extern int func_ov002_021e30b4(int,int,int);
extern void func_ov002_02244fe4(int,u32);
extern void func_ov002_02253b6c(int);
extern int func_ov002_02275ebc(void);
extern int func_ov002_02276bb8(void);
extern int func_ov002_02277e4c(void);
extern int func_ov002_02278780(void);
extern int func_ov002_022796ec(void);
#define S (*state)
#define CARD(p,s) (data_ov002_022cf16c[(p)&1].cards[s])
#define INDEX(c) ((c).side+(c).index*2)
static inline u32 PACK(u32 p,u32 s,u32 m,u16 id) {
 return ((p<<31)&0x80000000) | ((m<<25)&0x7e000000) | 0x200000 | ((s<<16)&0x1f0000) | id;
}
int func_ov002_02279b84(void) {
 struct State *state=&data_ov002_022cd300;
 int mode;
 int id;
 int enabled;
 int row;
 Event event;
 if(data_ov002_022cd300.busy) {
  if(func_ov002_02275ebc()) data_ov002_022cd300.busy=0;
  return 1;
 }
 if(data_ov002_022cd300.ready) {
  if(data_ov002_022cd300.notify && S.side==(data_ov002_022cd73c[1]^1)) {
   if(!data_ov002_022cd968.skip) return 1;
  } else {
   switch(data_ov002_022cd300.mode) {
   case 1: if(!func_ov002_02276bb8()) return 1; break;
   case 2: if(!func_ov002_02277e4c()) return 1; break;
   case 3: if(!func_ov002_02278780()) return 1; break;
   case 4: if(!func_ov002_022796ec()) return 1; break;
   }
   row=S.slot*20;
   id=CARD(S.side,S.slot).id;
   if(id) {
    int flags;
    enabled=*(u16 *)((char *)data_ov002_022cf1a4+(S.side&1)*0x868+row);
    flags=S.flags;
    event.side=S.side;
    event.slot=S.slot;
    event.flag=S.flag;
    event.kind=S.kind;
    event.index=INDEX(CARD(S.side,S.slot));
    event.a=(flags&0x10)>0;
    event.b=(flags&1)>0;
    event.distinct=S.distinct;
    switch(data_ov002_022cd300.mode) {
    case 1: mode=S.flag?6:9; break;
    case 2: mode=7; break;
    default: mode=8; break;
    }
    if(flags&0x20) {
     int p=CARD(S.side,S.slot).side;
     int i;
     for(i=5;i<10;i++) {
      struct Card *c=data_ov002_022cf16c[p&1].cards+i;
      if(c->id==0x1403 && CARD(p,i).enabled) {
       if(data_ov002_022ce288.active) func_ov002_021d90c0(p,i,event.index);
       else func_ov002_021e30b4(PACK(p,i,mode,c->id),(u16)INDEX(*c),*(u32 *)&event);
      }
     }
    }
    if(enabled) {
     if(mode==8) {
      if(S.id==0x1744) func_ov002_021e2d94(S.side,S.slot,5,1);
      if(func_ov002_021c8940(S.side,S.slot)==2) {
       int p,i,j;
       for(j=0;j<2;j++) {
        p=data_ov002_022d016c.side^j;
        for(i=0;i<=4;i++) {
         if(func_ov002_021baca8(p,i,0x1744) && !((CARD(p,i).status>>5)&1)) {
          if(func_ov002_021e30b4(PACK(p,i,mode,0x1744),(u16)INDEX(CARD(p,i)),*(u32 *)&event))
           func_ov002_021e2d94(p,i,5,1);
         }
        }
       }
      }
      if(func_ov002_021c8940(S.side,S.slot)==7) func_ov002_02253b6c(0x1a51);
     }
     if(!func_ov002_021c1d28(S.side,S.slot,0) && !data_ov002_022cf1a2[S.side&1].slots[S.slot].value) {
      int p,i,j;
      for(j=0;j<2;j++) {
       p=data_ov002_022d016c.side^j;
       for(i=5;i<10;i++) {
        if(func_ov002_021baca8(p,i,0x16d0))
         func_ov002_021e30b4(PACK(p,i,mode,0x16d0),(u16)INDEX(CARD(p,i)),*(u32 *)&event);
       }
      }
     }
     if(mode==6 || mode==8) {
      if(func_0202df78(S.id,0xfe4) || func_0202df78(S.id,0xfe5)) {
       int i;
       for(i=0;i<2;i++) {
        int p=data_ov002_022d016c.side^i;
        if(func_ov002_021baca8(p,10,0x183f)) func_ov002_021d90fc(p,10,1<<((event.side^event.a)*16));
       }
      }
     }
     if(func_ov002_021bad58(S.side,S.slot)) {
      switch(id) {
      case 0x1298: case 0x12bb: case 0x14b4: case 0x14bb: case 0x157b:
      case 0x1586: case 0x1612: case 0x163f: case 0x18f9: case 0x19c2:
       func_ov002_021e30b4(PACK(S.side,S.slot,mode,S.id),(u16)event.index,*(u32 *)&event);
       break;
      }
     }
     if(id==0x1a1f) func_ov002_021d59cc(S.side,S.slot,(u16)S.id,5,0);
     if(mode!=7) {
      int j,i;
      for(j=0;j<2;j++) {
       int p=data_ov002_022d016c.side^j;
       for(i=0;i<=4;i++) {
        if(func_ov002_021baca8(p,i,0x1398))
         func_ov002_021e30b4(PACK(p,i,mode,0x1398),(u16)INDEX(CARD(p,i)),*(u32 *)&event);
       }
      }
     }
     if(mode!=8) {
      int i;
      for(i=0;i<=4;i++) {
       if(func_ov002_021baca8(1-S.side,i,0x1387))
        func_ov002_021e30b4(PACK(1-S.side,i,mode,0x1387),(u16)INDEX(CARD(1-S.side,i)),*(u32 *)&event);
      }
     }
     if(mode==6) {
      int i;
      for(i=0;i<=4;i++) {
       if(func_ov002_021baca8(1-S.side,i,0x19a5))
        func_ov002_021e30b4(PACK(1-S.side,i,mode,0x19a5),(u16)INDEX(CARD(1-S.side,i)),*(u32 *)&event);
      }
     }
    }
    func_ov002_02244fe4((u16)mode,*(u32 *)&event);
    if(enabled && mode==6) {
     if(data_ov002_022d016c.side==S.side) {
      int level=func_ov002_021c84e0(S.side,S.slot);
      int count=func_ov002_021b3e94(S.side,11,0x17b0,level+1);
      if(count) {
       int i;
       func_ov002_021df6d4(S.side,0x17b0);
       func_ov002_021e2bd4();
       for(i=0;i<count;i++) func_ov002_021df938(1-S.side,(level+1)*500,1,0x17b0);
       func_ov002_021e2c5c();
      }
      func_ov002_021d5b80(S.side,11,0x17b0,1);
     }
     if(id==0x133d || id==0x13e8) {
      func_ov002_021df62c(S.side,S.slot,S.high);
      func_ov002_021e2bd4();
      func_ov002_021de480(S.side,S.slot,0,0);
      func_ov002_021e2c5c();
     }
    }
   }
   if(data_ov002_022cd300.notify && S.side==data_ov002_022cd73c[1]) func_ov002_021b1458(0x17,0,0,0);
  }
  data_ov002_022cd300.ready=0;
  return 1;
 }
 return 0;
}
