struct Ov002CardWord;
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 pad[3]; u16 slots[2]; };
struct Context { char pad[0x5a8]; int state; int index; };
extern struct Context gOv002_Chain;

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_StartSpecialSummon(int player, struct Ov002CardWord *card, int faceUp, int position, unsigned int sourceAndFlags);
int Ov002_ResolveMagiciansCircle(struct Self *self) {
 int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.index;
 switch (gOv002_Chain.state) {
 case 0x80:
  gOv002_Chain.index = 0;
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
  self->slots[side] = gOv002_Duel.replyValues[1];
  return 0x78;
 case 0x79:
  Ov002_RequestShowOtherDeck(1-side);
  return 0x78;
 case 0x78:
  if (++gOv002_Chain.index < 2) return 0x7f;
  gOv002_Chain.index = 0;
  Ov002_BeginEventGroup();
  return 0x77;
 case 0x77:
  if (self->slots[side] != 0) {
   struct Ov002CardWord *record = Ov002_GetCardWordByCopy(self->slots[side]);
   Ov002_StartSpecialSummon(side, record, 1, 0, (unsigned int)self->id << 16);
  }
  if (++gOv002_Chain.index < 2) return 0x77;
  return 0x6e;
 case 0x6e:
  Ov002_QueueDeckShuffle(gOv002_Duel.turnPlayer);
  Ov002_QueueDeckShuffle(1-gOv002_Duel.turnPlayer);
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}
