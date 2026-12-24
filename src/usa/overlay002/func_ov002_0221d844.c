#include "../game/ov002_duel.h"

struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern u16 func_ov002_0223dda4(struct node *, int);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern void func_ov002_021d6624(int, int, int);
extern void func_ov002_021df618(int, int);
extern void func_ov002_021e2a2c(int);
extern int func_0202e21c(int);
extern int func_ov002_0220e428(void *);
int func_ov002_0221d844(struct node *self) {
 int pair = func_ov002_0223dda4(self, 0);
 int player = (u8)pair;
 int slot = (u8)((u16)pair >> 8);
 int id = data_ov002_022cf08c.players[player & 1].slots[slot].card.id;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0 &&
      data_ov002_022cf08c.players[player & 1].slots[slot].active == 0 &&
      data_ov002_022cf08c.players[player & 1].slots[slot].value != 0) {
   func_ov002_021d6624(player, slot, 1);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  func_ov002_021df618(player, id);
  func_ov002_021e2a2c(0x1e);
  return 0x7e;
 case 0x7e:
  if (func_0202e21c(id) != 0) {
   if (func_ov002_0220e428(self) != 0) return 0;
  }
  func_ov002_021d6624(player, slot, 0);
  return 0;
 }
 return 0;
}
