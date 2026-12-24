#include "../game/ov002_duel.h"

struct Input { u16 card; u16 player:1; u16 row:5; u16 rest:10; u16 pad:6; u16 number:9; u16 rest4:1; };
struct Node;

extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_021c194c(int player, int row, int card);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d7010(int flag, unsigned short arg1, unsigned short arg2);
int func_ov002_02213154(struct Input *self) {
 int player=self->player;
 int row=self->row;
 Ov002Slot *slot = &data_ov002_022cf08c.players[player&1].slots[row];
 int out;
 if (self->number != slot->card.index*2+slot->card.player) return 0;
 if (data_ov002_022cf08c.players[player&1].slots[row].active==0) return 0;
 if (func_ov002_0223de48((struct Node *)self,0,&out)) {
  int player, row, other, idx, hi;
  player=self->player;
  row=self->row;
  hi=(int)(u16)out>>8;
  other=out&0xff;
  idx=hi&0xff;
  if (player!=other && func_ov002_021c194c(player,row,self->card) && func_ov002_021c194c(other,idx,self->card)) {
   func_ov002_021d5a90(player,row,self->card,1);
   func_ov002_021d5a90(other,idx,self->card,1);
   func_ov002_021d58dc(player,row,self->card,5,(u16)other);
   func_ov002_021d58dc(other,idx,self->card,5,(u16)player);
   func_ov002_021d7010(player,(u16)((u8)player|((u8)row<<8)),(u16)((u8)other|((u8)idx<<8)));
  }
 }
 return 0;
}
