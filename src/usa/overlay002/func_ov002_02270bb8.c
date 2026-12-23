#include "../game/ov002_selection.h"

struct Slot { unsigned int id:13; unsigned int rest:19; char pad[16]; };
extern char data_ov002_022cf08c[];
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_021ba024(int a, int b, int c);
extern int func_ov002_021c22cc(int a, int b);
int func_ov002_02270bb8(int player, int a, int b) {
 int sum = a + b;
 if (player != data_ov002_022cd220.player) return 0;
 if (sum > 4) return 0;
 if (((struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30))[sum].id == 0) return 0;
 if (func_ov002_021bc538(data_ov002_022cd220.player) == 0) {
  if (player != data_ov002_022cd220.player || func_ov002_021bc1a8(player, sum) == 0) return 0;
 }
 switch (data_ov002_022cd220.card) {
 case 0x1895:
  if (func_ov002_021ba024(player, sum, 0x1522)) return 0x800;
  break;
 case 0x19a6:
  if (func_ov002_021c22cc(player, sum) == 0) return 0;
  if (func_ov002_021ba024(player, sum, 0x18f9)) return 0x800;
  break;
 }
 return 0;
}
