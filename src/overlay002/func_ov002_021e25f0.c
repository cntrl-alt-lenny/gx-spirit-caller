#include "game/ov002_duel.h"

struct Out { unsigned a:9; unsigned c:1; unsigned d:4; unsigned e:1; unsigned f:1; unsigned g:1; unsigned h:1; unsigned rest:14; };

extern int func_ov002_021bd030(int a);
extern unsigned int func_0202b878(int a);
extern unsigned int func_0202b8c0(int a);
extern int func_ov002_021de480(int a, int b, int c, int d);
extern void func_ov002_02254a2c(int a);
extern void func_ov002_021d479c(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_02244fe4(int a, u32 b);
int func_ov002_021e25f0(int player, int idx, int flag) {
 union { struct Out fields; u32 value; } out;
 Ov002Player *p;
 int r = func_ov002_021bd030(player);
 int id;
 p = &data_ov002_022cf16c.players[player & 1];
 id = p->hand[idx].id;
 if (func_0202b878(id) == 0x16 && func_0202b8c0(id) == 2) {
  if (p->slots[10].card.id != 0) func_ov002_021de480(player, 10, 0, 0);
  r = 10;
 }
 func_ov002_02254a2c(player);
 func_ov002_021d479c((player ? 0x8000 : 0) | 0x50, id,
  (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
  data_ov002_022cf16c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf16c.players[player & 1].hand[idx].player);
 if (flag == 0) {
  struct Out *o = &out.fields;
  o->a = data_ov002_022cf16c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf16c.players[player & 1].hand[idx].player;
  o->c = player; o->d = idx; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
  func_ov002_02244fe4(10, out.value);
 }
 return r;
}
