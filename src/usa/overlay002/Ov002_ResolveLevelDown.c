#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 id; u16 side:1; u16 rest:15; u16 pad4; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct node;
struct Record { unsigned card:13; unsigned bit:1; unsigned pad:8; unsigned value:8; unsigned pad2:2; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_ReturnSlotToDeck(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern void func_ov002_0227ab74(int player, struct Record *card, int faceUp, int position,
        unsigned sourceAndFlags);
int Ov002_ResolveLevelDown(struct Node *self) {
 int x, y;
 int ret;
 struct Record *r;
 int flags;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere(self, 0, 0)) {
   ret = Ov002_GetTargetSlot((struct node *)self, 0);
   x = (u8)ret;
   y = (u8)((u16)ret >> 8);
   if (Ov002_EffectStillFitsSlot((int)self, x, y)) {
    *(u16 *)((char *)self + 0xa) = Ov002_GetSlotCardId(x, y);
    *(u16 *)((char *)self + 0xc) = data_ov002_022cf08c.players[x & 1].slots[y].card.player;
    if (Ov002_ReturnSlotToDeck((int)self, x, y)) {
     Ov002_QueueDeckShuffle(*(u16 *)((char *)self + 0xc));
     return 0x7f;
    }
   }
  }
  return 0;
 case 0x7f:
  if (!Ov002_CountFreeMonsterZones(*(u16 *)((char *)self + 0xc))) return 0;
  if (!Ov002_CanSpecialSummon(self->side)) return 0;
  if (!Ov002_ListCards(self->side, self->id, *(u16 *)((char *)self + 0xa) | (*(u16 *)((char *)self + 0xc) << 16))) return 0;
  Ov002_ShowPrompt(self->side, 0xf0);
  return 0x7e;
 case 0x7e:
  Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->id, *(u16 *)((char *)self + 0xa) | (*(u16
          *)((char *)self + 0xc) << 16));
  return 0x7d;
 case 0x7d:
  if (data_ov002_022cd664[self->side] == 1) {
   data_ov002_022cf08c.dialogResult = 0;
  } else {
   r = (struct Record *)Ov002_GetChosenListCard();
   Ov002_AskForCardPosition(0xf7, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit, 1);
  }
  return 0x7c;
 case 0x7c:
  flags = 0;
  if (*(u16 *)((char *)self + 0xc) != self->side) flags = 0x10;
  func_ov002_0227ab74(*(u16 *)((char *)self + 0xc), (struct Record *)Ov002_GetChosenListCard(), 1, data_ov002_022cf08c.dialogResult, (u16)flags | (self->id << 16));
  break;
 }
 return 0;
}
