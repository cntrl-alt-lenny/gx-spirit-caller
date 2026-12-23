#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];

extern int func_ov002_021ae3a4(int x);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02271434(int player, int a, int b);
extern void func_ov002_022903f0(int a, int b, int (*callback)(int,int,int));
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);
int func_ov002_02274500(void) {
 char buf[256];
 int side, index;
 switch(data_ov002_022cd220.phase) {
 case 0:
  data_ov002_022cd220.phase++;
 case 1:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1) data_ov002_022cf08c.dialogResult = 1;
  else { func_ov002_0229ce00(buf, (const char *)2, 2); func_ov002_021ae3a4((int)buf); }
  data_ov002_022cd220.count = 0;
  data_ov002_022cd220.phase++;
  return 0;
 case 2:
  if(data_ov002_022cf08c.dialogResult == 0) return -1;
 case 4:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   func_ov002_022903f0(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_02271434);
  else func_ov002_02259204((int)func_ov002_02271434);
  data_ov002_022cd220.phase++;
  return 0;
 case 3:
 case 5:
  if(func_ov002_0225930c() != 0) {
   side = data_ov002_022cf08c.selectedPlayer;
   index = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
   func_ov002_0229acd0(0x28, side, index, data_ov002_022cf08c.players[side & 1].slots[index].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[index].card.player);
   data_ov002_022cd220.list[data_ov002_022cd220.count++] = (u8)side | ((u8)index << 8);
   data_ov002_022cd220.phase++;
   return 0;
  }
  func_ov002_0229acd0(0x29, 0, 0, 0);
  data_ov002_022cd220.phase = 1;
  return 0;
 case 6:
  data_ov002_022cd220.savedCard = data_ov002_022cd220.card;
  return 1;
 }
 return 0;
}
