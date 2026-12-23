#include "../game/ov002_selection.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021c92ec(int a, int b, int bit);
int func_ov002_02271188(int player, int a, int b) {
 unsigned int card;
 int sum;
 int result;
 if (player != data_ov002_022cd220.player) return 0;
 sum = a + b;
 if (sum > 4) return 0;
 card = data_ov002_022cd220.card;
 switch (card) {
 case 0x1466: case 0x18b4: case 0x19ca:
  result = func_ov002_021c8860(player, sum);
  result = result == func_0202b824(card);
  break;
 case 0x16c9: case 0x16cb: case 0x16e4:
  result = func_ov002_021c92ec(player, sum, data_ov002_022cd220.part1 ? 2 : 1);
  break;
 default:
  result = func_ov002_021c92ec(player, sum, func_0202b83c(card));
  break;
 }
 return result ? 0x800 : 0;
}


