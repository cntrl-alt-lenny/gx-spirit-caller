#include "game/ov002_duel.h"

typedef struct { u16 f0,f2,f4,f6; char pad[0x804]; int active,state; unsigned int timer; } State;
extern State data_ov002_022ce950;

extern struct { int a,b,c; } gOv002_Battle;
extern struct { int a,player; } data_ov002_022cd73c;
extern int Card_IsToon(int unused0);
extern int func_ov002_021b0b0c(int arg0);
extern void func_ov002_021b0b54(int id,int value);
extern void func_ov002_021b0bdc(void *self,int arg);
extern void func_ov002_021b0c04(int self,int arg1);
extern void func_ov002_021b1f20(int,int,int,int,int);
extern int func_ov002_0229ade0(int,int,int,int);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_ChangeLifePoints(int arg) {
 int side;
 int kind,card,delta;
 side = (data_ov002_022ce950.f0 & 0x8000) ? 1:0;
 if(arg) delta=data_ov002_022ce950.f2; else delta=-data_ov002_022ce950.f2;
 kind=data_ov002_022ce950.f4;
 card=data_ov002_022ce950.f6;
 switch(data_ov002_022ce950.state) {
 case 0: {

  func_ov002_0229ade0(14,side,delta,(u16)(((unsigned char)kind<<8)|1));
  if(data_ov002_022cf16c.players[side&1].lifePoints>0 && data_ov002_022cf16c.players[side&1].lifePoints<=-delta) {
   data_ov002_022cf16c.lethalCard=card;
   switch(card) {
   case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
    if(gOv002_Battle.c) data_ov002_022cf16c.players[(1-side)&1].unk28=card;
    break;
   }
  }
  if(side==(data_ov002_022cd73c.player^1) && delta<0) {
   if(kind==1) {
    int amount=-delta;
    func_ov002_021b0bdc(3,amount);
    func_ov002_021b0c04(4,amount);
    func_ov002_021b0c04(10,amount);
    func_ov002_021b0bdc(9,func_ov002_021b0b0c(10));
    if(gOv002_Battle.c) {
     func_ov002_021b0c04(7,amount);
     if(Card_IsToon(card)) func_ov002_021b0c04(11,amount);
    }
    if(data_ov002_022cf16c.turnPlayer==(data_ov002_022cd73c.player^1)) {
     func_ov002_021b0bdc(5,amount);
     func_ov002_021b0c04(6,amount);
    }
    if(data_ov002_022cf16c.players[side&1].lifePoints>0 && data_ov002_022cf16c.players[side&1].lifePoints<=amount && side==(data_ov002_022cd73c.player^1)) func_ov002_021b0b54(8,amount);
   } else if(kind==0) {
    int amount=-delta;
    func_ov002_021b0bdc(1,amount);
    func_ov002_021b0c04(2,amount);
    func_ov002_021b0c04(10,amount);
    func_ov002_021b0bdc(9,func_ov002_021b0b0c(10));
    if(data_ov002_022cf16c.players[side&1].lifePoints>0 && data_ov002_022cf16c.players[side&1].lifePoints<=amount && side==(data_ov002_022cd73c.player^1)) func_ov002_021b0b54(8,amount);
   }
   func_ov002_021b0b54(55,-delta==data_ov002_022cf16c.players[side&1].lifePoints);
  }
  if(side==data_ov002_022cd73c.player && delta<0) func_ov002_021b0b54(54,1);
  if(side==data_ov002_022cd73c.player && delta>0) func_ov002_021b0c04(18,delta);
  data_ov002_022ce950.state++;
  break;
 }
 case 1:
  if(Ov002_IsScreenCommandBusy(14)) return;
  func_ov002_0229ade0(73,side,delta,kind);
  data_ov002_022ce950.state++;
  data_ov002_022ce950.timer=0;
  break;
 case 2:
  if(Ov002_IsScreenCommandBusy(73)) return;
  if(++data_ov002_022ce950.timer>10) data_ov002_022ce950.state++;
  break;
 case 3:
  func_ov002_0229ade0(14,side,delta,(u16)((unsigned char)kind<<8));
  data_ov002_022ce950.state++;
  break;
 case 4:
  if(Ov002_IsScreenCommandBusy(14)) return;
  if(delta<0) {
   int life=data_ov002_022cf16c.players[side&1].lifePoints;
   life+=delta;
   if(life<0) life=0;
   data_ov002_022cf16c.players[side&1].lifePoints=life;
  } else if(data_ov002_022cf16c.players[side&1].lifePoints!=0) data_ov002_022cf16c.players[side&1].lifePoints+=delta;
  if(kind==2 && side==data_ov002_022cf16c.turnPlayer) func_ov002_021b1f20(side,11,33,0x14c0,-delta);
  func_ov002_021b0bdc(19,data_ov002_022cf16c.players[data_ov002_022cd73c.player&1].lifePoints);
  func_ov002_021b0bdc(20,data_ov002_022cf16c.players[(data_ov002_022cd73c.player^1)&1].lifePoints-data_ov002_022cf16c.players[data_ov002_022cd73c.player&1].lifePoints);
  func_ov002_0229ade0(8,0,0,0);
  data_ov002_022ce950.active=0;
  break;
 }
}
