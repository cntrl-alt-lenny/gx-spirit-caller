#include "../game/ov002_duel.h"

struct Node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 low:6; u16 index:9; u16 high:1;
};

struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern int func_ov002_021ae3dc(int self, int idx);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern void func_ov002_0226afa4(int arg0, int arg1);
int func_ov002_021f9344(struct Node *self, int unused1) {
 switch (data_ov002_022ce1a8.step) {
 case 0:
  if (self->index != data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.index * 2 + data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.player) return -1;
  if (data_ov002_022cd664[self->owner] == 1) {
   data_ov002_022cf08c.dialogResult = Ov002_CountListableCards(self->owner, self->kind, 0) > 0;
  } else {
   if (Ov002_CountListableCards(self->owner, self->kind, 0) == 0)
    func_ov002_021ae3dc(0x142, self->index);
   else func_ov002_021ae3dc(0xec, self->index);
  }
  ++data_ov002_022ce1a8.step;
  return 0;
 case 1:
  if (data_ov002_022cf08c.dialogResult) {
   Ov002_QueueCardActivation(self->owner, self->slot, self->index);
   Ov002_SendSlotWithoutSourceId(self, self->owner, self->slot);
  } else {
   func_ov002_0226afa4(1-self->owner, 0x10d6);
   ++data_ov002_022ce1a8.step;
   return 0;
  }
  return 1;
 case 2: return -1;
 }
 return 1;
}
