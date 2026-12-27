#include "../game/ov002_duel.h"

struct Input {
 u16 card;
 u16 player:1; u16 row:5; u16 rest2:10;
 u16 pad4:2; u16 disabled:1; u16 pad5:3; u16 number:9; u16 pad6:1;
};
struct Node;
struct Row { unsigned id:13; unsigned low:1; unsigned pad:8; unsigned high:8; unsigned rest:2; u16 pad4, pad6, status; char tail[10]; };

extern unsigned int Card_GetType(int id);
extern void Ov002_QueueFlipCardDisplay(int player,int slot,int faceUp);
extern int Ov002_DestroySlot(int,int,int);
extern void Ov002_QueueSendCardId(int player,int cardId);
extern void Ov002_QueueWait(int threshold);
extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
int func_ov002_02213a38(struct Input *self, struct Input *other) {
 int out;
 int player, row, id, i;
 int ownrow;
 Ov002Player *initial;
 if(self->disabled) return 0;
 if(other==0) return 0;
 if(other->player==self->player) return 0;
 ownrow=self->row;
 initial=&data_ov002_022cf08c.players[self->player & 1];
 if(self->number != initial->slots[ownrow].card.index*2 + initial->slots[ownrow].card.player) return 0;
 switch(other->card) {
 case 0xffa: case 0x1086: case 0x12e6: case 0x132d: case 0x134c: case 0x134d: case 0x1364: case 0x149b: case 0x16b8:
  Ov002_IsTargetStillThere((struct Node *)other,0,&out);
  player=out & 0xff;
  row=((int)(u16)out >> 8)&0xff;
  id=(u16)data_ov002_022cf08c.players[player & 1].slots[(short)row].card.id;
  if(id==0) return 0;
  if(player==self->player && row==self->row) return 0;
  if(Card_GetType(id)==0x17) {
   if(data_ov002_022cf08c.players[player & 1].slots[(short)row].active==0) {
    Ov002_QueueFlipCardDisplay(player,row,1);
    Ov002_QueueSendCardId(self->player,id);
    Ov002_QueueWait(30);
    Ov002_QueueFlipCardDisplay(player,row,0);
   }
   Ov002_DestroySlot((int)self,self->player,self->row);
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 case 0x11f0:
  for(i=0;i<2;i++) {
   int rowOffset2, id2;
   int player2;
   u8 row2;
   unsigned base2;
   Ov002_IsTargetStillThere((struct Node *)other,i,&out);
   player2=out & 0xff;
   row2=(int)(u16)out >> 8;
   rowOffset2=(short)row2*20;
   base2=(u32)&data_ov002_022cf08c.players[player2 & 1];
   id2=(u16)((struct Row *)((char *)base2+rowOffset2+0x30))->id;
   if(id2 && Card_GetType(id2)==0x17 && *(u16 *)(base2+rowOffset2+0x38)==0) {
    Ov002_QueueFlipCardDisplay(player2,row2,1);
    Ov002_QueueSendCardId(self->player,id2);
    Ov002_QueueWait(30);
    Ov002_QueueFlipCardDisplay(player2,row2,0);
   }
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 case 0x1246: case 0x131b: case 0x131c: case 0x1321: {
  Ov002Player *players = data_ov002_022cf08c.players;
  for(i=5;i<=10;i++) {
   id=(u16)players[self->player & 1].slots[i].card.id;
   if(id && Card_GetType(id)==0x17 && players[self->player & 1].slots[i].active==0) {
    Ov002_QueueFlipCardDisplay(self->player,i,1);
    Ov002_QueueSendCardId(self->player,id);
    Ov002_QueueWait(30);
    Ov002_QueueFlipCardDisplay(self->player,i,0);
   }
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 }
 }
 return 0;
}
