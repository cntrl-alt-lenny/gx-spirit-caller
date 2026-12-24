#include "../game/ov002_duel.h"

struct State { u16 flags, slot, active, cleanup; char pad[2052]; int pending; };
extern struct State data_ov002_022ce870;

extern int Ov002_GetSlotCardId(int self, int arg1);
extern void Ov002_RecordSlotAttack(int self, int arg1);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void func_ov002_021b1e40(int a0, int a1, int a2, int a3, int a4);
extern void func_ov002_021b29d4(void);
void Ov002_CommandSetAttackUsed(void) {
 int player, slot, active, cleanup, card;
 player = (data_ov002_022ce870.flags & 0x8000) != 0;
 slot = data_ov002_022ce870.slot;
 active = data_ov002_022ce870.active;
 cleanup = data_ov002_022ce870.cleanup;
 card = Ov002_GetSlotCardId(player, slot);
 if (active != 0) {
  Ov002_RecordSlotAttack(player, slot);
  switch (card) {
  case 0xfa6: case 0xfa7:
   if (Ov002_SlotHasEffect(player, 11, card) == 0)
    func_ov002_021b1e40(player, 11, 1, 0xfa7, 0);
   break;
  case 0xff8:
   if (Ov002_SlotHasEffect(player, 11, card) == 0)
    func_ov002_021b1e40(player, 11, 1, card, 0);
   break;
  }
  if (cleanup != 0) func_ov002_021b29d4();
 } else {
  data_ov002_022cf08c.players[player & 1].slots[slot].flags &= ~0x400000;
 }
 data_ov002_022ce870.pending = 0;
}
