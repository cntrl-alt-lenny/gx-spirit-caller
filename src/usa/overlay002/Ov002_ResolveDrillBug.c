#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

struct Self {
 unsigned short card;
 unsigned short player:1;
 unsigned short rest:15;
 unsigned short pad:2;
 unsigned short blocked:1;
 unsigned short rest4:13;
};
struct State { char pad[0x5a8]; int mode; };
struct Ctrl {
 char pad[0x10];
 unsigned int a:13;
 unsigned int bit13:1;
 unsigned int b:8;
 unsigned int value:8;
 unsigned int c:2;
};
extern struct State data_ov002_022ce1a8;
extern struct Ctrl data_ov002_022cdb98;
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueWait(int threshold);
int Ov002_ResolveDrillBug(struct Self *self) {
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (Ov002_ListCards(self->player, self->card, 0) == 0) {
   Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
   return 0;
  }
  Ov002_QueueDeckShuffle(self->player);
  Ov002_QueueCommand((unsigned short)((self->player ? DUEL_CMD_PLAYER_BIT : 0) |
          DUEL_CMD_REORDER_DECK_CARD), DECK,
   (unsigned short)(data_ov002_022cdb98.value * 2 + data_ov002_022cdb98.bit13), 0);
  return 0x7f;
 case 0x7f:
  Ov002_QueueFlipDeckTopDisplay(self->player);
  Ov002_QueueWait(0x1e);
  Ov002_QueueFlipDeckTopDisplay(self->player);
  return 0;
 default: return 0;
 }
}
