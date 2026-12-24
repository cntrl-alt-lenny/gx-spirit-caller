#include "../game/ov002_duel.h"

struct Node { u16 id; u16 player:1; u16 pad:13; u16 other:1; u16 top:1; u16 pad4:6; u16 field:9; u16 top4:1; };

extern int Ov002_FindCard(u32 key);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c3528(int a, int b, int c);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_QueueMoveCopyRemovedToGrave(u32 arg0, u32 arg1);
extern void func_ov002_0227ab74(int a, Ov002CardWord *b, int c, int d, u32 e);
int func_ov002_0222a598(struct Node *self) {
 int player = self->player ^ self->other;
 int packed = Ov002_FindCard(self->field);
 int side = (unsigned char)packed;
 int index = (u16)((u32)packed >> 16);
 if (Ov002_CanSpecialSummon(player) == 0) return 0;
 if ((unsigned char)((u16)packed >> 8) == 15 && func_ov002_021c3528(player, side, index) != 0) {
  if (Ov002_CountFreeMonsterZones(player) != 0) {
   u16 id = self->id;
   int mode = 2;
   if (id == 0x16be) mode = 0;
   func_ov002_0227ab74(player, &data_ov002_022cf08c.players[side & 1].removed[index], 1, mode, (u32)id << 16);
  } else {
   if (Ov002_GoesToGrave(self->field) != 0) Ov002_QueueMoveCopyRemovedToGrave(side, self->field);
  }
 }
 return 0;
}
