#include "../game/ov002_duel.h"

typedef struct Ov002Self { u16 f0; u16 b0:1; u16 rest:15; } Card021c1e44;
struct State { char pad[0x5a8]; int state; unsigned index; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_0202b89c(int);
extern int func_0202b8fc(int);
extern int func_0202e1e0(int);
extern void func_ov002_021d6624(int,int,int);
extern int func_ov002_021de318(int,int);
extern void func_ov002_021e2460(void *,int,int,int);
extern void func_ov002_021e267c(int,int,int,int);
extern int func_ov002_021e26d0(int,int);
extern void func_ov002_021e2a2c(int);
/* Original omits unused argument. */
extern void func_ov002_021e2a4c();
/* Original omits unused argument. */
extern void func_ov002_021e2b6c();
extern int func_ov002_021e8a44(Card021c1e44 *,int,int);
extern int func_ov002_021f1da4(struct Ov002Self *,int,int);
extern int func_ov002_02213564(void);
extern unsigned func_ov002_02257668(void *,int (*)(void *,int,int));
extern int func_ov002_02257790(void *self, int (*fn)());
extern void func_ov002_02259204(int);
int func_ov002_0221356c(Card021c1e44 *self) {
 int other = 1-self->b0;
 int i;
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  func_ov002_021e26d0(other,1);
  for(i=0;i<=10;i++) {
   if(func_ov002_021e8a44(self,other,i)) func_ov002_021d6624(other,i,1);
  }
  return 0x7f;
 case 0x7f:
  func_ov002_021e2a4c(self);
  func_ov002_021de318((int)self,func_ov002_02257668(self,(int (*)(void *,int,int))func_ov002_021f1da4));
  data_ov002_022ce1a8.index=0;
  return 0x7e;
 case 0x7e: {
  if(data_ov002_022ce1a8.index < data_ov002_022cf08c.players[other&1].handCount) {
  int id;
  do {
   id=data_ov002_022cf08c.players[other&1].hand[data_ov002_022ce1a8.index].id;
   if(func_0202e1e0(id)) {
    int yes=0;
    switch(self->f0) {
    case 0x123b: yes=func_0202b89c(id)>=1500; break;
    case 0x188c: yes=func_0202b8fc(id)<=1500; break;
    }
    if(yes) {
     func_ov002_021e2460(other,data_ov002_022ce1a8.index,(int)&data_ov002_022cf08c.players[other&1].hand[data_ov002_022ce1a8.index],1);
     return 0x7e;
    }
   }
   data_ov002_022ce1a8.index++;
  } while(data_ov002_022ce1a8.index < data_ov002_022cf08c.players[other&1].handCount); }
  return 0x7d;
 }
 case 0x7d: {
  int player;
  func_ov002_021e2b6c(self);
  player=self->b0;
  func_ov002_021e267c(1-player,self->f0,(u16)(((u8)((data_ov002_022cf08c.turnPlayer==player)+4)<<4)|1),0);
  return 0x7c;
 }
 case 0x7c:
  if(data_ov002_022cf08c.players[other&1].handCount==0) {
   if(!func_ov002_02257790(self,func_ov002_021e8a44)) return 0;
  }
  if(data_ov002_022cd664[self->b0]==1) func_ov002_021e2a2c(30);
  else func_ov002_02259204((int)func_ov002_02213564);
  return 0x7b;
 case 0x7b:
  for(i=0;i<=10;i++) {
   if(func_ov002_021e8a44(self,other,i)) func_ov002_021d6624(other,i,0);
  }
  func_ov002_021e26d0(1-self->b0,0);
  return 0;
 }
 return 0;
}
