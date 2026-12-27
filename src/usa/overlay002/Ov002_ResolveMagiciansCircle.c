#include "../game/ov002_duel.h"

struct Self { u16 id; u16 pad[3]; u16 slots[2]; };
struct Context { char pad[0x5a8]; int state; int index; };
struct Record;
extern struct Context data_ov002_022ce1a8;

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov002_0227ab74(int player, struct Record *card, int faceUp, int position,
        unsigned int sourceAndFlags);
int Ov002_ResolveMagiciansCircle(struct Self *self) {
 int side = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.index;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  data_ov002_022ce1a8.index = 0;
  self->slots[0] = 0;
  self->slots[1] = 0;
  return 0x7f;
 case 0x7f:
  if (Ov002_CanSpecialSummon(side) == 0) return 0x78;
  if (Ov002_CountFreeMonsterZones(side) == 0) return 0x78;
  if (Ov002_ListCards(side, self->id, 0) == 0) return 0x79;
  Ov002_RequestCardListChoice(side, self->id, 0);
  return 0x7e;
 case 0x7e:
  self->slots[side] = data_ov002_022cf08c.replyValues[1];
  return 0x78;
 case 0x79:
  func_ov002_0226af64(1-side);
  return 0x78;
 case 0x78:
  if (++data_ov002_022ce1a8.index < 2) return 0x7f;
  data_ov002_022ce1a8.index = 0;
  func_ov002_021e2a4c();
  return 0x77;
 case 0x77:
  if (self->slots[side] != 0) {
   struct Record *record = Ov002_GetCardWordByCopy(self->slots[side]);
   func_ov002_0227ab74(side, record, 1, 0, (unsigned int)self->id << 16);
  }
  if (++data_ov002_022ce1a8.index < 2) return 0x77;
  return 0x6e;
 case 0x6e:
  Ov002_QueueDeckShuffle(data_ov002_022cf08c.turnPlayer);
  Ov002_QueueDeckShuffle(1-data_ov002_022cf08c.turnPlayer);
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
