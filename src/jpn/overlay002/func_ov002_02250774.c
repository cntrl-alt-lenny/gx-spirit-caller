#include "../game/ov002_duel.h"

struct Msg {
 u16 id;
 u16 owner:1; u16 slot:5; u16 r1:6; u16 mode:2; u16 r:2;
 u16 a:6; u16 b:9; u16 c:1;
 u16 pad;
 u32 more[4];
};

extern int func_0202e2ec(int unused0);
extern int func_ov002_021e788c(void *self, int player, int idx);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02250774(int player) {
 int flags[5];
 struct Msg m = {0};
 int i;
 int any = 0;
 int j;
 m.owner = player;
 m.slot = 11;
 m.mode = 0;
 for (i = 0; i <= 4; i++) {
  if (data_ov002_022cf08c.players[player & 1].slots[i].card.id && data_ov002_022cf08c.players[player & 1].slots[i].active) {
   any = 1;
   flags[i] = 1;
  } else {
   flags[i] = 0;
  }
 }
 if (!any) return;
 i = 0;
 if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
 do {
  Ov002CardWord *c = &data_ov002_022cf08c.players[player & 1].grave[i];
  int id = c->id;
  if (func_0202e2ec(id) != 0) {
   m.id = id;
   m.b = c->index * 2 + c->player;
   for (j = 0; j <= 4; j++) {
    if (flags[j] && func_ov002_021e788c(&m, player, j) == 1) {
     func_ov002_02253370(player, 0xe, i);
     break;
    }
   }
  }
  i++;
 } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
 }
}
