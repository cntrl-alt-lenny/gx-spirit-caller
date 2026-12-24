#include "game/ov002_duel.h"

struct Self { u16 id; u16 pad[3]; u16 slots[2]; };
struct Context { char pad[0x5a8]; int state; int index; };
struct Record;
extern struct Context data_ov002_022ce288;

extern int Ov002_GetCardWordByCopy(int unused0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0226b194(int arg0, int arg1, int arg2);
extern void func_ov002_0227ac64(int a, struct Record *b, int c, int d, unsigned int e);
int Ov002_ResolveMagiciansCircle(struct Self *self) {
 int side = data_ov002_022cf16c.turnPlayer ^ data_ov002_022ce288.index;
 switch (data_ov002_022ce288.state) {
 case 0x80:
  data_ov002_022ce288.index = 0;
  self->slots[0] = 0;
  self->slots[1] = 0;
  return 0x7f;
 case 0x7f:
  if (Ov002_CanSpecialSummon(side) == 0) return 0x78;
  if (Ov002_CountFreeMonsterZones(side) == 0) return 0x78;
  if (Ov002_ListCards(side, self->id, 0) == 0) return 0x79;
  func_ov002_0226b194(side, self->id, 0);
  return 0x7e;
 case 0x7e:
  self->slots[side] = data_ov002_022cf16c.replyValues[1];
  return 0x78;
 case 0x79:
  func_ov002_0226b054(1-side);
  return 0x78;
 case 0x78:
  if (++data_ov002_022ce288.index < 2) return 0x7f;
  data_ov002_022ce288.index = 0;
  func_ov002_021e2b3c();
  return 0x77;
 case 0x77:
  if (self->slots[side] != 0) {
   int record = Ov002_GetCardWordByCopy(self->slots[side]);
   func_ov002_0227ac64(side, (struct Record *)record, 1, 0, (unsigned int)self->id << 16);
  }
  if (++data_ov002_022ce288.index < 2) return 0x77;
  return 0x6e;
 case 0x6e:
  Ov002_QueueDeckShuffle(data_ov002_022cf16c.turnPlayer);
  Ov002_QueueDeckShuffle(1-data_ov002_022cf16c.turnPlayer);
  func_ov002_021e2c5c();
  return 0;
 }
 return 0;
}
