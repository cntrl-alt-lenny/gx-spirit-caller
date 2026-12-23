#include "../game/ov002_selection.h"

struct Phase { u32 phase:8; u32 count:8; u32 rest:16; };
struct Global { char pad[0xd44]; unsigned int limit; char pad2[0x28]; int a,b,c; };
extern struct Phase data_ov002_022cd238;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char *func_0202b798(int idx);
extern char *func_0202b7dc(int idx);
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021af8f0(int player,int phase,int card,int arg);
extern u32 *func_ov002_021aff6c(int id);
extern int func_ov002_021b3dec(int arg0,int arg1,int arg2);
extern void func_ov002_021d8038(int arg0,void *arg1,int arg2);
extern int func_ov002_021de4e4(int a,int b,int c);
/* The original leaves the unused parameter unspecified. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_0225923c(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_0226e37c(int value);
extern int func_ov002_02271188(int player,int a,int b);
extern void func_ov002_022903f0(int player,int card,int (*cb)(int,int,int));
extern void func_ov002_0229cd4c(char *dst,int fmt,const char *str);
extern void func_ov002_0229ce00(char *dst,const char *fmt,int val);
int func_ov002_02273c84(void) {
 char out[256];
 char tmp[256];
 char *text;
 int amount;
 switch(data_ov002_022cd220.phase) {
 case 0:
  func_ov002_021e2a4c();
 case 4:
  amount=func_ov002_0226e37c(data_ov002_022cd220.card);
  switch(data_ov002_022cd220.card) {
  case 0x1466: case 0x18b4: case 0x19ca:
   text=func_0202b798(func_0202b824(data_ov002_022cd220.card)); break;
  case 0x16c9: case 0x16cb: case 0x16e4:
   text=func_0202b7dc(data_ov002_022cd220.part2 ? 2:1); break;
  default:
   text=func_0202b7dc(func_0202b83c(data_ov002_022cd220.card)); break;
  }
  data_ov002_022cd220.part1=amount;
  if(func_ov002_021b3dec(data_ov002_022cd220.player,11,0x14a0)) {
   if(amount>=2) {
    func_ov002_0229cd4c(tmp,0xd6,text);
    func_ov002_0229ce00(out,tmp,amount);
   } else func_ov002_0229cd4c(out,0xd8,text);
   data_ov002_022cd220.phase=5;
  } else {
   if(amount>=2) {
    func_ov002_0229cd4c(tmp,0xd7,text);
    func_ov002_0229ce00(out,tmp,amount);
   } else func_ov002_0229cd4c(out,0xd9,text);
   data_ov002_022cd220.phase=1;
  }
  if(data_ov002_022cd664[data_ov002_022cd220.player]==0)
   func_ov002_021ae320(data_ov002_022cd220.player,(int)out);
  return 0;
 case 1:
  switch(data_ov002_022cd220.card) {
  case 0x18b4:
   func_ov002_021af8f0(data_ov002_022cd220.player,0x47,data_ov002_022cd220.card,data_ov002_022cd220.part2);
   break;
  default:
   func_ov002_021af8f0(data_ov002_022cd220.player,(data_ov002_022cd220.part1<0x20 ? data_ov002_022cd220.part1:0x20)+6,data_ov002_022cd220.card,data_ov002_022cd220.part2);
  }
  data_ov002_022cd238.phase++;
  data_ov002_022cd220.part1=0;
  return 0;
 case 2:
  data_ov002_022cd238.count++;
  if(data_ov002_022d008c.limit>=data_ov002_022cd220.part1) {
   func_ov002_021d8038(data_ov002_022cd220.player,func_ov002_021aff6c(data_ov002_022cd220.part1),0);
   return 0;
  }
  else data_ov002_022cd238.phase++;
  return 0;
 case 3:
  switch(data_ov002_022cd220.card) {
  case 0x16c9: case 0x16cb: case 0x16e4:
   if(data_ov002_022cd220.part2++==0) {
    data_ov002_022cd220.phase=4; return 0;
   }
   break;
  case 0x18b4: data_ov002_022cd220.list[0]=data_ov002_022d008c.limit; break;
  }
  func_ov002_021e2b6c();
  data_ov002_022cd220.count=0;
  return 1;
 case 5:
  if(data_ov002_022cd664[data_ov002_022cd220.player]==1)
   func_ov002_022903f0(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_02271188);
  else func_ov002_0225923c((int)func_ov002_02271188);
  data_ov002_022cd238.phase++;
  return 0;
 case 6:
  if(func_ov002_0225930c()) {
   func_ov002_021de4e4(data_ov002_022d008c.a,data_ov002_022d008c.b+data_ov002_022d008c.c,0);
   data_ov002_022cd238.count--;
   if(data_ov002_022cd220.part1==0) {
    data_ov002_022cd220.phase=3; return 0;
   }
  }
  data_ov002_022cd238.phase--;
  return 0;
 }
 return 0;
}


