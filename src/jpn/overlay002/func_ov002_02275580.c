#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int,int);
extern int func_ov002_021deb3c(int,int,int,unsigned short);
/* The original calls these without setting their unused argument. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_02259204(int);
extern int func_ov002_0225930c(void);
extern int func_ov002_022719c4(void);
extern int func_ov002_0227539c(int,int,int);
extern void func_ov002_022903f0(int,int,int (*)(int,int,int));
int func_ov002_02275580(void) {
 if (!data_ov002_022cd220.flag1) return func_ov002_022719c4();
 switch (data_ov002_022cd220.phase) {
 case 0:
  data_ov002_022cd220.count = 0;
  func_ov002_021ae320(data_ov002_022cd220.player, 0x3a);
 case 2:
  if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   func_ov002_022903f0(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_0227539c);
  else func_ov002_02259204((int)func_ov002_0227539c);
  data_ov002_022cd220.phase++;
  return 0;
 case 1: case 3:
  if (!func_ov002_0225930c()) return -1;
  data_ov002_022cd220.list[data_ov002_022cd220.count++] =(u8)data_ov002_022cf08c.selectedPlayer | ((u8)(data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex) << 8);
  data_ov002_022cd220.phase++;
  return 0;
 case 4:
  func_ov002_021e2a4c();
  func_ov002_021deb3c((u8)data_ov002_022cd220.list[0],(u8)(data_ov002_022cd220.list[0] >> 8),0,0);
  func_ov002_021deb3c((u8)data_ov002_022cd220.list[1],(u8)(data_ov002_022cd220.list[1] >> 8),0,0);
  func_ov002_021e2b6c();
  data_ov002_022cd220.count=0;
  data_ov002_022cd220.phase++;
  return 0;
 case 5: return 1;
 }
 return 0;
}
