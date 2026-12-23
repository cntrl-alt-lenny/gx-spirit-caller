#include "../game/ov002_duel.h"

struct Msg {
 u16 id;
 u16 owner:1; u16 slot:5; u16 r1:6; u16 mode:2; u16 r:2;
 u16 a:6; u16 b:9; u16 c:1;
 u16 pad;
 u32 more[4];
};

extern u32 func_0202b86c(int id);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021e788c(void *self, int player, int idx);
extern void func_ov002_02253370(int a, int b, int c);
void func_ov002_0224ff5c(int player) {
 int flags[5];
 struct Msg m = {0};
 int i;
 int any = 0;
 int j;
 Ov002Player *pl;
 m.owner = player;
 m.slot = 11;
 m.mode = 0;
 pl = &data_ov002_022cf08c.players[player & 1];
 for (i = 0; i <= 4; i++) {
  if (pl->slots[i].card.id && pl->slots[i].active && func_ov002_021c8860(player, i) == 0xf) {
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
  Ov002CardWord *c = &pl->grave[i];
  int id = c->id;
  if (func_0202b86c(id) == 3) {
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
