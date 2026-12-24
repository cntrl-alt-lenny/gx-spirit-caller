#include "../game/ov002_duel.h"

struct Self { u16 kind; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5a8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_DiscardHandCard(void *arg0, int arg1, int arg2);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_GetFittingSlots(void *self);
int Ov002_ResolveTheLawOfTheNormal(struct Self *self) {
 switch (data_ov002_022ce1a8.phase) {
 case 0x80: {
  int side=self->side;
  if (data_ov002_022cf08c.players[side & 1].handCount==0) return 0x7f;
  Ov002_DiscardHandCard(side,0,0);
  return 0x80;
 }
 case 0x7f: {
  int side=1-self->side;
  if (data_ov002_022cf08c.players[side & 1].handCount==0) return 0x7e;
  Ov002_DiscardHandCard(side,0,1);
  return 0x7f;
 }
 case 0x7e: {
  int mask=Ov002_GetFittingSlots(self) ^ 0xffffffff;
  Ov002_DestroySlots((int)self,mask ^ (1 << (self->side*16+self->slot)));
  return 0;
 }
 default: return 0;
 }
}
