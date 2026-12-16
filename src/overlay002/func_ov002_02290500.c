typedef unsigned int u32;
typedef int (*Predicate)(int,int,int);
struct Card { u32 raw; };
struct Player { char pad[12]; u32 count; char pad2[272]; struct Card cards[466]; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern int data_ov002_022cd524;
struct Globals { char pad[0xd6c]; int player; };
extern struct Globals data_ov002_022d016c;
extern int func_ov002_0229049c(Predicate fn);
extern void func_ov002_02259774(int,int,int,int);
extern void func_ov002_02259834(void);
extern int func_ov002_0227c678(int,int,int);
extern unsigned short func_0202b9b0(unsigned short);
extern int func_ov002_022815a4(int,int);
/* The unsigned division helper returns the remainder in the high word. */
extern unsigned long long func_020b3a7c(u32, u32);
extern u32 func_ov002_021b00d0(u32);
extern int func_ov002_0228c864(int,u32,int (*)(int,int));
extern int func_ov002_0228c924(int,Predicate,int (*)(int,int));
extern int func_ov002_0228c9bc(int,int (*)(int,int,unsigned int),int,int);
extern int func_ov002_0228cb48(int,u32);
extern int func_ov002_0228cdc0(int,u32,int);
extern int func_ov002_0228cf94(int,u32);
extern int func_ov002_0228d0ac(int,u32,int);
extern int func_ov002_0228d544(int,Predicate,int,int);
extern int func_ov002_0228d95c(int,int);
extern int func_ov002_0228dabc(int,int);
extern int func_ov002_0228dd28(int,int);
extern void func_ov002_0228de34(void *);
extern int func_ov002_0228deac(int,int);
extern int func_ov002_0228deec(int,int);
/* This caller supplies only two arguments to the four-argument thunk. */
extern int func_ov002_021bb90c();
extern int func_ov002_021c3ae4(int,int);
extern int func_ov002_021c3b60(int,int);
void func_ov002_02290500(int player,int kind,int (*callback)()) {
 int id;
 u32 mask;
 int slot,other;
 data_ov002_022cd524=player;
 data_ov002_022d016c.player=player;
 mask=func_ov002_0229049c(callback);
 switch(kind) {
 case 1:
  other=1-player;
  slot=func_ov002_0228cdc0(other,mask,0);
  if(slot>=0) { func_ov002_02259774(other,slot,0,11); return; }
  slot=func_ov002_0228d0ac(player,mask,0);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 2: case 0x15dc: case 0x16d3: case 0x1888:
  slot=func_ov002_0228d544(player,callback,1,0);
  if(slot>=0) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 case 3:
  slot=func_ov002_0228d544(player,callback,0,0);
  if(slot>=0) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 case 0x139c:
  slot=func_ov002_0228c864(player,mask,func_ov002_0228dabc);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 0x1544: case 0x15f3:
  other=1-player;
  slot=func_ov002_0228cdc0(other,mask,1);
  if(slot>=0) { func_ov002_02259774(other,slot,0,11); return; }
  slot=func_ov002_0228cf94(player,mask);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 0x142a:
  slot=func_ov002_0228c864(player,mask,func_ov002_0228d95c);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  slot=func_ov002_0228cf94(player,mask);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 0x12dc:
  other=1-player;
  slot=func_ov002_0228cdc0(other,mask,0);
  if(slot>=0) { func_ov002_02259774(other,slot,0,11); return; }
  slot=func_ov002_0228c864(player,mask,func_ov002_0228dd28);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 0x1578: case 0x16df: case 0x1764:
  other=1-player;
  slot=func_ov002_0228cdc0(other,mask,0);
  if(slot>=0) { func_ov002_02259774(other,slot,0,11); return; }
  slot=func_ov002_0228cf94(player,mask);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 case 0x15e8: case 0x18d9:
  slot=func_ov002_0228c924(player,callback,func_ov002_0228deac);
  if(slot>=0) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 case 0x1678: case 0x1889:
  slot=func_ov002_0228c9bc(player,callback,1,1);
  if(slot>=0) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 case 0x1324: case 0x132b: case 0x1462: case 0x14ab: case 0x14e8:
 case 0x1509: case 0x150d: case 0x1546: case 0x1928: case 0x1a70:
  other=1-player;
  slot=func_ov002_0228c924(other,callback,func_ov002_0228deec);
  if(slot>=0) { func_ov002_02259774(other,11,slot,11); return; }
  break;
 case 0x198d:
  {
   unsigned short key, bits;
   struct Card *card;
   struct Player *state;
   u32 offset=(player&1)*0x868;
   u32 i=0;
   if(i<*(u32 *)(data_ov002_022cf178+offset)) {
    state=&data_ov002_022cf16c[player&1];
    card=state->cards;
    do {
     bits=card->raw << 3;
     key=bits >> 3;
     id=key;
     if(func_ov002_0227c678(player,1,id & 0xffff)==0 && (int)func_0202b9b0(key)>=3 && func_ov002_022815a4(id,0)==0) {
      func_ov002_02259774(player,11,i,11); return;
     }
     i++; card++;
    } while(i<state->count);
   }
   func_ov002_02259834(); return;
  }
 case 0x198e: { union { void (*effect)(void *); int (*score)(int,int); } cb; cb.effect=func_ov002_0228de34;
  slot=func_ov002_0228c864(player,mask,cb.score);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 } case 0x1a31:
  slot=func_ov002_0228c924(player,callback,func_ov002_0228deac);
  if(func_ov002_021bb90c(player,0x190b)) slot=func_ov002_021c3ae4(player,0x1917);
  if(func_ov002_021bb90c(player,0x160a)) slot=func_ov002_021c3b60(player,0x1620);
  if(slot>=0 && callback(player,11,slot)) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 }
 {
  int pass;
  for(pass=0;pass<2;pass++) {
   u32 i;
   struct Player *state;
   int side=player^(pass==0);
   state=&data_ov002_022cf16c[side&1];
   u32 index=func_ov002_021b00d0(state->count);
   for(i=0;i<state->count;i++) {
    index=func_020b3a7c(index+1,((struct Player *)state)->count) >> 32;
    if(callback(side,11,index)) { func_ov002_02259774(side,11,index,11); return; }
   }
  }
 }
 other=1-player;
 slot=func_ov002_0228cb48(other,mask);
 if(slot>=0) { func_ov002_02259774(other,slot,0,11); return; }
 slot=func_ov002_0228cb48(player,mask);
 if(slot<0) return;
 func_ov002_02259774(player,slot,0,11);
}
