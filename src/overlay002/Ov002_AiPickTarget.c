#include "game/ov002_duel.h"

typedef int (*Predicate)(int,int,int);

extern char data_ov002_022cf178[];
extern int data_ov002_022cd524;

extern int func_ov002_0229049c(Predicate fn);
extern void func_ov002_02259774(int,int,int,int);
extern void func_ov002_02259834(void);
extern int func_ov002_0227c678(int,int,int);
extern int Card_GetDeckLimit(int id);
extern int func_ov002_022815a4(int,int);
/* The unsigned division helper returns the remainder in the high word. */
extern unsigned long long _u32_div_f(u32, u32);
extern u32 Ov002_Random(u32);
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
extern void func_ov002_0228de34(void *, int);
extern int func_ov002_0228deac(int,int);
extern int func_ov002_0228deec(int,int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountInHand(int,int);
extern int Ov002_FindInHandById(int,int);
void Ov002_AiPickTarget(int player,int kind,int (*callback)()) {
 int id;
 u32 mask;
 int slot,other;
 data_ov002_022cd524=player;
 data_ov002_022cf16c.selectionPlayer=player;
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
   Ov002CardWord *card;
   Ov002Player *state;
   u32 offset=(player&1)*0x868;
   u32 i=0;
   if(i<*(u32 *)(data_ov002_022cf178+offset)) {
    state=&data_ov002_022cf16c.players[player&1];
    card=state->hand;
    do {
     id=card->id;
     if(func_ov002_0227c678(player,1,id & 0xffff)==0 && Card_GetDeckLimit(id)>=3 && func_ov002_022815a4(id,0)==0) {
      func_ov002_02259774(player,11,i,11); return;
     }
     i++; card++;
    } while(i<state->handCount);
   }
   func_ov002_02259834(); return;
  }
 case 0x198e: { union { void (*effect)(void *, int); int (*score)(int,int); } cb; cb.effect=func_ov002_0228de34;
  slot=func_ov002_0228c864(player,mask,cb.score);
  if(slot>=0) { func_ov002_02259774(player,slot,0,11); return; }
  break;
 } case 0x1a31:
  slot=func_ov002_0228c924(player,callback,func_ov002_0228deac);
  if(Ov002_CountFaceUpCardsOf(player,0x190b)) slot=Ov002_CountInHand(player,0x1917);
  if(Ov002_CountFaceUpCardsOf(player,0x160a)) slot=Ov002_FindInHandById(player,0x1620);
  if(slot>=0 && callback(player,11,slot)) { func_ov002_02259774(player,11,slot,11); return; }
  break;
 }
 {
  int pass;
  for(pass=0;pass<2;pass++) {
   u32 i;
   Ov002Player *state;
   int side=player^(pass==0);
   state=&data_ov002_022cf16c.players[side&1];
   u32 index=Ov002_Random(state->handCount);
   for(i=0;i<state->handCount;i++) {
    index=_u32_div_f(index+1,((Ov002Player *)state)->handCount) >> 32;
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
