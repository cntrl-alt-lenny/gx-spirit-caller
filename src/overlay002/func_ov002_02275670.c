#include "game/ov002_selection.h"

struct Command { char pad[0xd70]; int a,b,c; };
extern int data_ov002_022cd744[];
extern struct Command data_ov002_022d016c;
extern void func_ov002_021ae400(int,int);
extern int func_ov002_021dec2c(int,int,int,unsigned short);
/* The original calls these without setting their unused argument. */
extern void func_ov002_021e2b3c();
extern void func_ov002_021e2c5c();
extern void func_ov002_022592ec(int);
extern int func_ov002_022593f4(void);
extern int func_ov002_02271ab4(void);
extern int func_ov002_0227548c(int,int,int);
extern void func_ov002_02290500(int,int,int (*)(int,int,int));
int func_ov002_02275670(void) {
 if (!data_ov002_022cd300.flag1) return func_ov002_02271ab4();
 switch (data_ov002_022cd300.phase) {
 case 0:
  data_ov002_022cd300.count = 0;
  func_ov002_021ae400(data_ov002_022cd300.player, 0x3a);
 case 2:
  if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
   func_ov002_02290500(data_ov002_022cd300.player,data_ov002_022cd300.card,func_ov002_0227548c);
  else func_ov002_022592ec((int)func_ov002_0227548c);
  data_ov002_022cd300.phase++;
  return 0;
 case 1: case 3:
  if (!func_ov002_022593f4()) return -1;
  data_ov002_022cd300.list[data_ov002_022cd300.count++] =(u8)data_ov002_022d016c.a | ((u8)(data_ov002_022d016c.b + data_ov002_022d016c.c) << 8);
  data_ov002_022cd300.phase++;
  return 0;
 case 4:
  func_ov002_021e2b3c();
  func_ov002_021dec2c((u8)data_ov002_022cd300.list[0],(u8)(data_ov002_022cd300.list[0] >> 8),0,0);
  func_ov002_021dec2c((u8)data_ov002_022cd300.list[1],(u8)(data_ov002_022cd300.list[1] >> 8),0,0);
  func_ov002_021e2c5c();
  data_ov002_022cd300.count=0;
  data_ov002_022cd300.phase++;
  return 0;
 case 5: return 1;
 }
 return 0;
}
