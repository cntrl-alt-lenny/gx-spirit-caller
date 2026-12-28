#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
extern struct { char pad[0x5a8]; int state, count, other; } gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
int Ov002_ResolveMagicalMallet(struct Self *self) {
 int player = self->side;
 switch (gOv002_Chain.state) {
 case 0x80:
  gOv002_Chain.count = 0;
  gOv002_Chain.other = 0;
  player = self->side;
  if (!gOv002_Duel.players[player & 1].handCount) return 0;
  Ov002_ShowPrompt(player,0x1f);
  return 0x7f;
 case 0x7f:
  if (!gOv002_Duel.players[player & 1].handCount) return 0x7d;
  if (gOv002_PlayerTypes[player] == 1)
   Ov002_AiPickTarget(player,self->id,Ov002_GetOwnListableHandAction);
  else Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
  return 0x7e;
 case 0x7e:
  if (Ov002_IsTargetPicked()) {
   int index = gOv002_Duel.selectedIndex;
   if (player != gOv002_Duel.players[self->side & 1].hand[index].player)
    gOv002_Chain.other = 1;
   gOv002_Chain.count++;
   Ov002_QueueMoveCopyHandToDeck(self->side,index,1);
   return 0x7f;
  }
  return gOv002_Chain.count ? 0x7d : 0x80;
 case 0x7d:
  Ov002_QueueDeckShuffle(player);
  if (gOv002_Chain.other) Ov002_QueueDeckShuffle(1-player);
  return 0x7c;
 case 0x7c:
  Ov002_DrawCards(player,gOv002_Chain.count);
  return 0;
 }
 return 0;
}
