#include "../game/ov002_duel.h"

struct Node { u16 id; u16 owner:1; u16 slot:5; u16 rest:10; u16 low:6; u16 value:9; u16 high:1; };
extern char data_ov002_022ce1a8[];

extern int Ov002_GetSlotAttribute(int a, int b);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int low, int high);
int Ov002_ResolveSelectNewAttribute(struct Node *self) {
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80:
  if (self->value != data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.index * 2 + data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.player) return 0;
  if (data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].active == 0) return 0;
  Ov002_RequestAttribute(self->owner, self->id, 1, (1 << Ov002_GetSlotAttribute(self->owner, self->slot)) ^ 0xff);
  return 0x7f;
 case 0x7f:
  Ov002_QueueSetSlotCounter(self->owner,self->slot,data_ov002_022cf08c.replyValues[1]);
  Ov002_QueueAddSlotEffect(self->owner,self->slot,self->id,3,(u16)data_ov002_022cf08c.serial);
  return 0;
 }
 return 0;
}
