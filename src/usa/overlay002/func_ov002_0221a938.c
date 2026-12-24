#include "../game/ov002_duel.h"

struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; } Card021c1e44;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_GetSlotAttack(int a, int b);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_DealEffectDamage(struct Card *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
int func_ov002_0221a938(struct Card *self) {
 int packed;
 int side;
 int index;
 if ((data_ov002_022cf08c.flags & 1)) return 0;
 if (!((data_ov002_022cf08c.flags >> 1) & 1)) return 0;
 if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
  packed = Ov002_GetTargetSlot((struct node *)self, 0);
  side = (u8)packed;
  index = (u8)((u16)packed >> 8);
  if (data_ov002_022cf08c.players[side & 1].slots[index].active) {
   switch (self->id) {
   case 0x1380:
    Ov002_QueueGainLifePoints(self->side, Ov002_GetSlotAttack(side, index));
    break;
   case 0x1404:
    if (!func_ov002_021c1d64((Card021c1e44 *)self, side, index)) {
     Ov002_QueueCommand((side ? 0x8000 : 0) | 0x20, index, 0, 0);
     Ov002_DealEffectDamage(self, side, Ov002_GetSlotAttack(side, index));
    }
    break;
   case 0x176a:
    if (!func_ov002_021c1d64((Card021c1e44 *)self, side, index)) {
     Ov002_QueueCommand((side ? 0x8000 : 0) | 0x20, index, 0, 0);
     Ov002_QueueGainLifePoints(self->side, Ov002_GetSlotAttack(side, index));
    }
    break;
   }
  }
 }
 return 0;
}
