#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 card; };
extern char data_ov002_022ce1a8[];

extern int Ov002_RunCanActivateTest(void *effect, int context);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Card_HasSameName(int first, int second);
extern void Ov002_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flag);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
int Ov002_ResolveDDDesignator(struct Self *self, int arg1) {
 u32 i;
 int card = self->card;
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80: {
  int n;
  if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
  Ov002_QueueSetHandOpen(1-self->player, 1);
  Ov002_QueueWait(0x1e);
  n = Ov002_CountInHand(1-self->player, (u16)card);
  if (n == 0) return 0x78;
  if (n == 1) {
   i = 0;
   if (i < data_ov002_022cf08c.players[(1-self->player)&1].handCount) {
    do {
     if (Card_HasSameName(data_ov002_022cf08c.players[(1-self->player)&1].hand[i].id, card) != 0)
      data_ov002_022cf08c.replyValues[0] = i;
     i++;
    } while (i < data_ov002_022cf08c.players[(1-self->player)&1].handCount);
   }
   return 0x7e;
  }
  return 0x7f;
 }
 case 0x7f:
  Ov002_RequestDDDesignatorHandChoice(1-self->player, self->id, card);
  return 0x7e;
 case 0x7e:
  Ov002_QueueRemoveFromPlayByHandCopy(1-self->player, &data_ov002_022cf08c.players[(1-self->player)&1].hand[data_ov002_022cf08c.replyValues[0]], 1);
  return 0x64;
 case 0x78:
  Ov002_ShowPrompt(self->player, MSG_NO_HAND_TARGET);
  return 0x77;
 case 0x77:
  Ov002_RequestRandomHandChoice(self->player, 1);
  return 0x64;
 case 0x64:
  Ov002_QueueSetHandOpen(1-self->player, 0);
  return 0;
 }
 return 0;
}
