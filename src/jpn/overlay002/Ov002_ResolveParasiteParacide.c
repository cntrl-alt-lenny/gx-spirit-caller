#include "../game/ov002_duel.h"

typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct Self { u16 id; u16 side:1; u16 row:5; u16 pad:6; u16 mode:2; u16 pad2:2; u16 pad3:6; u16 key:9; u16 pad4:1; };
struct State { char pad[0x5a8]; int state, index, value; };

extern struct State data_ov002_022ce1a8;
extern int Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int func_ov002_021de9d8(int a, int side, int idx);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_DestroyHandCard(void *self, int a, int b, int c);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveParasiteParacide(struct Self *self) {
 if (self->mode != 2) {
  int side = self->side;
  int row = self->row;
  Ov002CardWord *entry = &data_ov002_022cf08c.players[side & 1].slots[row].card;
  if (self->key != entry->index * 2 + entry->player) return 0;
  if (data_ov002_022cf08c.players[side & 1].slots[row].active == 0) return 0;
  Ov002_AddPlayerEffect(1 - side, self->id, 5, self->key);
  func_ov002_021de9d8((int)self, self->side, self->row);
  Ov002_QueueDeckShuffle(1 - self->side);
 } else {
  int index;
  int value;
  Ov002CardWord *record;
  switch (data_ov002_022ce1a8.state) {
  case 0x80:
   index = Ov002_FindInHand(self->side, self->key);
   if (index >= 0) {
    if (Ov002_CountFreeMonsterZones(self->side) == 0 || Ov002_CanSpecialSummon(self->side) == 0) {
     Ov002_DestroyHandCard(self->side, index, (int)&data_ov002_022cf08c.players[self->side & 1].hand[index], 0);
     return 0;
    }
    data_ov002_022ce1a8.index = index;
    return 0x7f;
   }
   return 0;
  case 0x7f:
   value = Ov002_FindFreeMonsterZone(self->side);
   index = data_ov002_022ce1a8.index;
   record = &data_ov002_022cf08c.players[self->side & 1].hand[index];
   data_ov002_022ce1a8.value = value;
   func_ov002_0227ab74(self->side, record, 1, 1, 1);
   return 0x7e;
  case 0x7e:
   Ov002_QueueAddSlotEffect(self->side, data_ov002_022ce1a8.value, self->id, 5, self->side);
   Ov002_DealEffectDamage((Card *)self, self->side, 1000);
   return 0;
  }
 }
 return 0;
}
