#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:6; u16 kind:6; u16 :4; u16 :2; u16 blocked:1; u16 :13; u16 pad; u16 masks[4]; };
struct State { char pad[0x5a8]; int mode, player, timer; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cdba8;
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern int func_ov002_021d81a8(int arg0,Ov002CardWord *rec,int arg2);
extern void func_ov002_021d86ec(int arg0);
extern void func_ov002_021d8750(unsigned player,unsigned mask);
extern int func_ov002_021de318(int a,int b);
extern int func_ov002_021deda4(struct Self *,int);
extern void func_ov002_021df618(int arg0,int arg1);
/* Original omits the unused fourth parameter. */
extern void func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern void func_ov002_021e27c4(int arg0);
extern void func_ov002_021e2a2c(int arg0);
/* Original omits the unused parameter. */
extern void func_ov002_021e2a4c();
/* Original omits the unused parameter. */
extern void func_ov002_021e2b6c();
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02217c6c(struct Self *self) {
 Ov002Player *row;
 int mode, zero;
 int player, side, id, i;

 if (self->blocked) return 0;

 mode=data_ov002_022ce1a8.mode;
 switch(mode) {
 case 0x80:
  func_ov002_021de318((int)self,0x1f001f);
  if(self->kind == 0x15) { func_ov002_021deda4(self,0); func_ov002_021deda4(self,1); }
  return 0x7f;
 case 0x7f:

  data_ov002_022ce1a8.player=data_ov002_022cf08c.turnPlayer;
  data_ov002_022ce1a8.timer=5;
  self->masks[0]=self->masks[1]=0;
  self->masks[2]=func_ov002_021ca1d8(0);
  self->masks[3]=func_ov002_021ca1d8(1);
  func_ov002_021e2a2c(30); func_ov002_021e2a4c();
  return 0x7e;
 case 0x7e:
  player=data_ov002_022ce1a8.player;
  if(data_ov002_022cf08c.players[player&1].deckCount) {
   row=&data_ov002_022cf08c.players[player&1];
   side=row->deck[0].player; id=row->deck[0].id;
   func_ov002_021df618(player,id);
   if(!func_ov002_021c97ac(player,13,0)) func_ov002_021e2728(player);
   func_ov002_021d86ec(player);
   if(func_0202e1e0(id) && (int)func_0202b854(id)<5 && func_ov002_021ca360(player,id)) {
    if(func_ov002_021bc538(side)>0 && self->masks[side+2]!=0) {
     func_ov002_021b90e4(&data_ov002_022cdba8,(const int *)row->deck); return 0x7d;
    }
    func_ov002_021e1304(player,1,0); return 0x7a;
   }
   return 0x7c;
  }
  return 0x7a;
 case 0x7d:
  side=((Ov002CardWord *)&data_ov002_022cdba8)->player;
  func_ov002_0227acc8(side,&data_ov002_022cdba8,0,0);
  self->masks[side] |= 1<<func_ov002_021bc5e4(side);
  return 0x7a;
 case 0x7c:
  player=data_ov002_022ce1a8.player;
  func_ov002_021d81a8(player,data_ov002_022cf08c.players[player&1].deck,0);
  return 0x7a;
 case 0x7a:
  if(--data_ov002_022ce1a8.timer>0) return 0x7e;
  data_ov002_022ce1a8.player=1-data_ov002_022ce1a8.player;
  data_ov002_022ce1a8.timer=5;
  return data_ov002_022ce1a8.player!=data_ov002_022cf08c.turnPlayer ? 0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) { player=data_ov002_022cf08c.turnPlayer^i; func_ov002_021d8750(player,self->masks[player]); }
  for(i=0;i<2;i++) func_ov002_021e27c4(data_ov002_022cf08c.turnPlayer^i);
  func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}
