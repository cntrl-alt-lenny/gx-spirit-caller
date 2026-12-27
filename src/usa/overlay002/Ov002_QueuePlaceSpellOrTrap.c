#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Out { unsigned a:9; unsigned c:1; unsigned d:4; unsigned e:1; unsigned f:1; unsigned g:1; unsigned h:1; unsigned rest:14; };

extern int Ov002_FindFreeSpellZone(int self);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_DestroySlotByCardId(int a, int b, int c, int d);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);
extern void Ov002_RecordEvent(int event, u32 details);
int Ov002_QueuePlaceSpellOrTrap(int player, int idx, int flag) {
 union { struct Out fields; u32 value; } out;
 Ov002Player *p;
 int r = Ov002_FindFreeSpellZone(player);
 int id;
 p = &data_ov002_022cf08c.players[player & 1];
 id = p->hand[idx].id;
 if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == 2) {
  if (p->slots[FIELD_SLOT].card.id != 0) Ov002_DestroySlotByCardId(player, FIELD_SLOT, 0, 0);
  r = 10;
 }
 Ov002_PayChainEnergyCost(player);
 Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_PLACE_SPELL_OR_TRAP, id,
  (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
  data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player);
 if (flag == 0) {
  struct Out *o = &out.fields;
  o->a = data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player;
  o->c = player; o->d = idx; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
  Ov002_RecordEvent(10, out.value);
 }
 return r;
}
