#include "../game/ov002_duel.h"

struct Out { unsigned a:9; unsigned c:1; unsigned d:4; unsigned e:1; unsigned f:1; unsigned g:1; unsigned h:1; unsigned rest:14; };

extern int Ov002_FindFreeSpellZone(int a);
extern unsigned int Card_GetType(int a);
extern unsigned int Card_GetIcon(int a);
extern int Ov002_DestroySlotByCardId(int a, int b, int c, int d);
extern void func_ov002_02254944(int a);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_02244efc(int a, u32 b);
int Ov002_QueuePlaceSpellOrTrap(int player, int idx, int flag) {
 union { struct Out fields; u32 value; } out;
 Ov002Player *p;
 int r = Ov002_FindFreeSpellZone(player);
 int id;
 p = &data_ov002_022cf08c.players[player & 1];
 id = p->hand[idx].id;
 if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == 2) {
  if (p->slots[10].card.id != 0) Ov002_DestroySlotByCardId(player, 10, 0, 0);
  r = 10;
 }
 func_ov002_02254944(player);
 Ov002_QueueCommand((player ? 0x8000 : 0) | 0x50, id,
  (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
  data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player);
 if (flag == 0) {
  struct Out *o = &out.fields;
  o->a = data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player;
  o->c = player; o->d = idx; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
  func_ov002_02244efc(10, out.value);
 }
 return r;
}
