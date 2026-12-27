#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Ov002Self {
 u16 f0; u16 b0:1; u16 rest2:15;
 u16 pad4:2; u16 blocked:1; u16 rest4:13;
 u16 pad6;
 u16 arr8[4]; u16 saved;
};
struct Self; struct Node; struct node; struct Record;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Ent { u32 number:9; u32 side:1; u32 slot:4; u32 face:1; u32 active:1; u32 flag:1; u32 flag2:1; u32 rest:14; };
struct Global { char pad[0x5a8]; int state; int count; int value; };
extern struct Global data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_SelectListCardByOrder(s32 order);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern void func_ov002_021d6ba8(struct Ov002Self *self, int player, int idx);
extern void func_ov002_021d8750(unsigned player, unsigned mask);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(struct Self *self, int arg1);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227ab74(int player, struct Record *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveMagicalHats(struct Ov002Self *self, int arg1) {
 struct Ent entry;
 int packed, count, idx;
 int i, j, event;
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 128:
  if (!Ov002_CanActivateSetTwoCardsDuringEnemyBattle((struct Self *)self, arg1)) return 0;
  if (!Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) return 0;
  if (Ov002_ListCards(self->b0, self->f0, 0)<2) {
   Ov002_ShowPrompt(self->b0, MSG_NO_DECK_TARGET); return 110;
  }
  self->saved = ((struct Slot *)&self->arr8[0])->number;
  packed = Ov002_GetTargetSlot((struct node *)self, 0);
  self->arr8[0] = (unsigned char)((u16)packed>>8);
  return 126;
 case 126:
  Ov002_ShowPrompt(self->b0, 32); return 125;
 case 125:
  Ov002_OpenCardList(self->b0, 8, self->f0, 0); return 124;
 case 124:
  idx = self->arr8[0];
  data_ov002_022ce1a8.value = data_ov002_022cf08c.players[self->b0 & 1].slots[idx].active+(data_ov002_022cf08c.players[self->b0 & 1].slots[idx].value<<1);
  if (Ov002_CountActiveCards(0x135d)) {
   if (data_ov002_022cf08c.players[self->b0 & 1].slots[self->arr8[0]].value == 0)
    Ov002_TryChangePosition(self, self->b0, self->arr8[0], 0, 0);
  } else func_ov002_021d6ba8(self, self->b0, self->arr8[0]);
  data_ov002_022ce1a8.count = 0; return 123;
 case 123:
  count = data_ov002_022ce1a8.count;
  if (count<2) {
   idx = Ov002_FindFreeMonsterZone(self->b0);
   Ov002_SelectListCardByOrder(count+1);
   Ov002_QueueWait(15);
   func_ov002_0227ab74(self->b0, (struct Record *)Ov002_GetChosenListCard(), 0, 1, 0);
   self->arr8[count+1] = idx;
   data_ov002_022ce1a8.count++; return 123;
  }
  data_ov002_022ce1a8.count = 0; return 122;
 case 122:
  for (i = 0; i < 3; i++) Ov002_QueueAddSlotEffect(self->b0, self->arr8[i], self->f0, 1, 0);
  return 121;
 case 121:
  func_ov002_021d8750(self->b0, (1<<self->arr8[0])|(1<<self->arr8[1])|(1<<self->arr8[2]));
  return 120;
 case 120:
  func_ov002_021e2a4c();
  for (j = 0; j < 3; j++) {
   idx = self->arr8[j];
   entry.side = self->b0;
   entry.slot = idx;
   entry.active = data_ov002_022cf08c.players[self->b0 & 1].slots[idx].active;
   entry.face = data_ov002_022cf08c.players[self->b0 & 1].slots[idx].value;
   entry.number = data_ov002_022cf08c.players[self->b0 & 1].slots[idx].card.index*2+data_ov002_022cf08c.players[self->b0 & 1].slots[idx].card.player;
   entry.flag = 0; entry.flag2 = 0;
   if (entry.number == self->saved) {
    if (data_ov002_022ce1a8.value != entry.active+(entry.face<<1)) {
     event = 0;
     if (entry.active != (data_ov002_022ce1a8.value&1)) {
      if (!entry.active) event = 9;
     } else event = 11;
     if (event) Ov002_RecordEvent((u16)event, *(u32 *)&entry);
    }
   } else Ov002_RecordEvent(8, *(u32 *)&entry);
  }
  func_ov002_021e2b6c();
  Ov002_QueueDeckShuffle(self->b0); return 0;
 case 110: func_ov002_0226af64(1-self->b0); return 100;
 case 100: Ov002_QueueDeckShuffle(self->b0); return 0;
 default: return 0;
 }
}
