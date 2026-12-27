#include "../game/ov002_duel.h"

struct Obj {
 u16 id;
 u16 side:1; u16 rest2:15;
 u16 pad4:2; u16 disabled:1; u16 rest4:13;
};
struct Slot { u32 id:13; u32 rest:19; char pad[4]; u16 active; char tail[10]; };
extern char data_ov002_022ce1a8[];

extern char *Card_GetAttributeName(int attribute);
extern void Ov002_ShowOpponentSelection(int player, const char *selection);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern int Ov002_DestroySlots(int a, int b);
extern void Ov002_RequestAttribute(int player, int effectId, int low, int high);
int Ov002_ResolveEarthshaker(struct Obj *self) {
 int i, j, side, bit, mask;
 struct Slot *slot;
 if (self->disabled) return 0;
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80:
  Ov002_RequestAttribute(self->side, self->id, 2, 0xff);
  return 0x7f;
 case 0x7f:
  Ov002_RequestAttribute(1-self->side, self->id, 1, data_ov002_022cf08c.replyValues[0]);
  return 0x7e;
 case 0x7e:
  Ov002_ShowOpponentSelection(self->side, Card_GetAttributeName(data_ov002_022cf08c.replyValues[1]));
  return 0x7d;
 case 0x7d:
  bit = data_ov002_022cf08c.replyValues[1];
  mask = 0;
  for (i=0;i<2;i++) {
   if (i) side=self->side; else side=1-self->side;
   for (j=0;j<5;j++) {

    if (data_ov002_022cf08c.players[side&1].slots[j].card.id && data_ov002_022cf08c.players[side&1].slots[j].active) {
     if (Ov002_SlotHasAttribute(side,j,bit)) mask |= 1 << (side*16+j);
    }
   }
  }
  Ov002_DestroySlots((int)self,mask);
  return 0;
 }
 return 0;
}
