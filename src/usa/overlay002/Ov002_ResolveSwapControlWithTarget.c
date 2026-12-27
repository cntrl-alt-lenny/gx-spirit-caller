#include "../game/ov002_duel.h"

struct Input { u16 card; u16 player:1; u16 row:5; u16 rest:10; u16 pad:6; u16 number:9; u16 rest4:1; };
struct Node;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_CanChangeControl(int self, int idx, int id);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueSwapSlots(int flag, unsigned short arg1, unsigned short arg2);
int Ov002_ResolveSwapControlWithTarget(struct Input *self) {
 int player=self->player;
 int row=self->row;
 Ov002Slot *slot = &data_ov002_022cf08c.players[player&1].slots[row];
 int out;
 if (self->number != slot->card.index*2+slot->card.player) return 0;
 if (data_ov002_022cf08c.players[player&1].slots[row].active==0) return 0;
 if (Ov002_IsTargetStillThere((struct Node *)self,0,&out)) {
  int player, row, other, idx, hi;
  player=self->player;
  row=self->row;
  hi=(int)(u16)out>>8;
  other=out&0xff;
  idx=hi&0xff;
  if (player!=other && Ov002_CanChangeControl(player,row,self->card) && Ov002_CanChangeControl(other,idx,self->card)) {
   Ov002_QueueRemoveSlotEffect(player,row,self->card,1);
   Ov002_QueueRemoveSlotEffect(other,idx,self->card,1);
   Ov002_QueueAddSlotEffect(player,row,self->card,5,(u16)other);
   Ov002_QueueAddSlotEffect(other,idx,self->card,5,(u16)player);
   Ov002_QueueSwapSlots(player,(u16)((u8)player|((u8)row<<8)),(u16)((u8)other|((u8)idx<<8)));
  }
 }
 return 0;
}
