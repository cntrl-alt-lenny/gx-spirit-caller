#include "../game/ov002_duel.h"

typedef struct { u16 f0,f2,f4,f6; char pad[0x804]; int active,state; unsigned int timer; } State;
extern State data_ov002_022ce870;

extern struct { int a,b,c; } gOv002_Battle;
extern struct { int a,player; } data_ov002_022cd65c;
extern int Card_IsToon(int unused0);
extern int func_ov002_021b0a2c(int arg0);
extern void func_ov002_021b0a74(int id,int value);
extern void func_ov002_021b0afc(void *self,int arg);
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_ChangeLifePoints(int arg) {
 int side;
 int kind,card,delta;
 side = (data_ov002_022ce870.f0 & 0x8000) ? 1:0;
 if(arg) delta=data_ov002_022ce870.f2; else delta=-data_ov002_022ce870.f2;
 kind=data_ov002_022ce870.f4;
 card=data_ov002_022ce870.f6;
 switch(data_ov002_022ce870.state) {
 case 0: {

  func_ov002_0229acd0(14,side,delta,(u16)(((unsigned char)kind<<8)|1));
  if(data_ov002_022cf08c.players[side&1].lifePoints>0 && data_ov002_022cf08c.players[side&1].lifePoints<=-delta) {
   data_ov002_022cf08c.lethalCard=card;
   switch(card) {
   case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
    if(gOv002_Battle.c) data_ov002_022cf08c.players[(1-side)&1].unk28=card;
    break;
   }
  }
  if(side==(data_ov002_022cd65c.player^1) && delta<0) {
   if(kind==1) {
    int amount=-delta;
    func_ov002_021b0afc(3,amount);
    func_ov002_021b0b24(4,amount);
    func_ov002_021b0b24(10,amount);
    func_ov002_021b0afc(9,func_ov002_021b0a2c(10));
    if(gOv002_Battle.c) {
     func_ov002_021b0b24(7,amount);
     if(Card_IsToon(card)) func_ov002_021b0b24(11,amount);
    }
    if(data_ov002_022cf08c.turnPlayer==(data_ov002_022cd65c.player^1)) {
     func_ov002_021b0afc(5,amount);
     func_ov002_021b0b24(6,amount);
    }
    if(data_ov002_022cf08c.players[side&1].lifePoints>0 && data_ov002_022cf08c.players[side&1].lifePoints<=amount && side==(data_ov002_022cd65c.player^1)) func_ov002_021b0a74(8,amount);
   } else if(kind==0) {
    int amount=-delta;
    func_ov002_021b0afc(1,amount);
    func_ov002_021b0b24(2,amount);
    func_ov002_021b0b24(10,amount);
    func_ov002_021b0afc(9,func_ov002_021b0a2c(10));
    if(data_ov002_022cf08c.players[side&1].lifePoints>0 && data_ov002_022cf08c.players[side&1].lifePoints<=amount && side==(data_ov002_022cd65c.player^1)) func_ov002_021b0a74(8,amount);
   }
   func_ov002_021b0a74(55,-delta==data_ov002_022cf08c.players[side&1].lifePoints);
  }
  if(side==data_ov002_022cd65c.player && delta<0) func_ov002_021b0a74(54,1);
  if(side==data_ov002_022cd65c.player && delta>0) func_ov002_021b0b24(18,delta);
  data_ov002_022ce870.state++;
  break;
 }
 case 1:
  if(Ov002_IsScreenCommandBusy(14)) return;
  func_ov002_0229acd0(73,side,delta,kind);
  data_ov002_022ce870.state++;
  data_ov002_022ce870.timer=0;
  break;
 case 2:
  if(Ov002_IsScreenCommandBusy(73)) return;
  if(++data_ov002_022ce870.timer>10) data_ov002_022ce870.state++;
  break;
 case 3:
  func_ov002_0229acd0(14,side,delta,(u16)((unsigned char)kind<<8));
  data_ov002_022ce870.state++;
  break;
 case 4:
  if(Ov002_IsScreenCommandBusy(14)) return;
  if(delta<0) {
   int life=data_ov002_022cf08c.players[side&1].lifePoints;
   life+=delta;
   if(life<0) life=0;
   data_ov002_022cf08c.players[side&1].lifePoints=life;
  } else if(data_ov002_022cf08c.players[side&1].lifePoints!=0) data_ov002_022cf08c.players[side&1].lifePoints+=delta;
  if(kind==2 && side==data_ov002_022cf08c.turnPlayer) func_ov002_021b1e40(side,11,33,0x14c0,-delta);
  func_ov002_021b0afc(19,data_ov002_022cf08c.players[data_ov002_022cd65c.player&1].lifePoints);
  func_ov002_021b0afc(20,data_ov002_022cf08c.players[(data_ov002_022cd65c.player^1)&1].lifePoints-data_ov002_022cf08c.players[data_ov002_022cd65c.player&1].lifePoints);
  func_ov002_0229acd0(8,0,0,0);
  data_ov002_022ce870.active=0;
  break;
 }
}
