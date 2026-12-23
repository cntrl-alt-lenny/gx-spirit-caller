#include "../game/ov002_selection.h"

struct Phase { u32 phase:8; u32 rest:24; };
struct Global { char pad[0xd44]; int result; };
struct Command { u16 side:1; u16 slot:4; u16 spare:9; u16 flag:1; u16 kind:1; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern struct Global data_ov002_022d008c;
extern int func_020305b4(int a);
extern void func_ov002_021ae558(int p, unsigned int b, unsigned int c);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
extern int func_ov002_021dea94(int a, int b);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern int func_ov002_021e277c(int a);
extern int func_ov002_022767c4(int a);
extern int func_ov002_02278690(void);
extern int func_ov002_022861bc(int a,int b,int c,int d,int e,int f);
int func_ov002_022795fc(void) {
 Ov002Selection *s = &data_ov002_022cd220;
 switch (s->phase) {
 case 0:
  if(s->mode == 2) {
   if(data_ov002_022cd664[s->player] == 1)
    data_ov002_022d008c.result = func_ov002_022861bc(s->player,s->card,s->active,s->count,(int)s->list,1);
   else func_ov002_021ae558(0xf7,s->index,s->active);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 1: {
  int mask;
  int i;
  if(s->mode == 2) {
   s->mode = data_ov002_022d008c.result;
   if(s->mode == 0) s->active = 1;
  }
  if(s->active) func_ov002_021d46ac((s->player ? 0x8000 : 0) | 0x60,s->card,s->mode,6);
  mask=0;
  s->distinct=0;
  for(i=0;i<s->count;i++) {
   func_ov002_021d46ac((u16)(((s->list[i]&0xff) ? 0x8000 : 0) | 0x4a),(unsigned char)(s->list[i]>>8),0,0);
   if(i==0 || s->list[i] != s->list[i-1]) s->distinct++;
  }
  for(i=0;i<s->count;i++) {
   u16 v=s->list[i];
   mask |= 1 << (((v>>8)&0xff) + ((int)(unsigned char)v<<4));
  }
  func_ov002_021dea94(s->player,mask);
  data_ov002_022cd238.phase++;
  return 0;
 }
 case 2: {
  u16 amount;

  if(s->savedCard==0x1578 || s->savedCard==0x1a92) {
   func_ov002_021e267c(s->player,(u16)s->card,1,0);
   s->player ^= 1;
  }
  amount=0;
  switch(s->card) {
  case 0x18b4: {
   int v=data_ov002_022cd220.list[0]*700;
   if(v>0xffff) v=0xffff;
   amount=(u16)v;
   break;
  }
  }
  {
   int side=s->player;
   int slot=s->slot;
   int flag=s->active;
   int kind=s->mode;
   func_ov002_021d46ac(0x2d,(u16)((side&1)|((slot&31)<<1)|0x40|((flag&1)<<14)|((kind&1)<<15)),(u16)s->index,amount);
  }  if(func_020305b4(s->card)) data_ov002_022cd220.phase=3;
  else data_ov002_022cd220.phase=8;
  return 0;
 }
 case 3: case 4: case 5: case 6: case 7:
  return func_ov002_022767c4(0x21);
 default:
  if(func_ov002_02278690()) {
   switch(s->card) {
   case 0x112e: case 0x128c: case 0x196b: case 0x196c: case 0x196d: case 0x196e:
    func_ov002_021e277c(s->player);
   }
   return 1;
  }
  return 0;
 }
}





