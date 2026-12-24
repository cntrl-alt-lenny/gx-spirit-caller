#include "../game/ov002_duel.h"

struct node {
 u16 id; u16 info;
 u16 pad:2; u16 flag:1; u16 rest4:13;
 u16 count0:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int state; int index; int mask; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
struct Node0223def4;
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Card_IsSpecialSummonOnly(int a);
extern int func_ov002_021b3d48(int arg0, int arg1, int arg2);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c3304(int a, int b, int c);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
/* The first argument is a player number, as passed by the original caller. */
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int a, Ov002CardWord *b, int c, int d, u32 e);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02219644(struct node *self, int unused1) {
 int player = (u8)Ov002_GetTargetSlot(self, data_ov002_022ce1a8.index);
 int idx;
 Ov002CardWord *card;
 if (self->flag) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  data_ov002_022ce1a8.index = 0;
  idx = Ov002_CanSpecialSummon(0);
  data_ov002_022ce1a8.mask = idx | (Ov002_CanSpecialSummon(1) << 1);
  func_ov002_021e2a4c();
  return 0x7f;
 case 0x7f:
  if (data_ov002_022ce1a8.index < self->count && Ov002_CountFreeMonsterZones(player) != 0 && ((data_ov002_022ce1a8.mask >> player) & 1)) {
   idx = Ov002_FindInGrave(player, Ov002_GetTargetCopy((struct Node0223def4 *)self, data_ov002_022ce1a8.index));
   if (idx >= 0 && func_ov002_021c3304(player, player, idx) != 0) {
    card = &data_ov002_022cf08c.players[player & 1].grave[idx];
    switch (self->id) {
    case 0x133b:
     if (card->id == self->id) {
      if (func_ov002_021b3d48(player, 11, self->id) >= 10) break;
      Ov002_AddPlayerEffect(player, self->id, 1, 0);
     }
     func_ov002_0227acc8(player, card, Card_IsSpecialSummonOnly(card->id) != 0, self->id << 16);
     break;
    case 0x1365:
     if (Ov002_LacksPlayerEffect1A1B(player) != 0)
      func_ov002_0227ab74(player, card, 0, 1, self->id << 16);
     break;
    case 0x1990:
     func_ov002_0227ab74(player, card, 1, 1, self->id << 16);
     break;
    }
   }
  }
  return 0x7e;
 case 0x7e:
  data_ov002_022ce1a8.index++;
  return data_ov002_022ce1a8.index >= 2 ? 100 : 0x7f;
 case 100:
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
