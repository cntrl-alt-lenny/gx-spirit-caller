#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Card { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 blocked:1; u16 rest4:13; u16 pad6; u16 saved; u16 current; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
int Ov002_ResolveExchange(struct Card *self) {
 Ov002CardWord *p;
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (data_ov002_022cf08c.players[0].handCount==0 || data_ov002_022cf08c.players[1].handCount==0) return 0;
  Ov002_RequestChooseOtherHandCard(self->side,self->id,1);
  return 0x7f;
 case 0x7f:
  p=data_ov002_022cf08c.players[(1-self->side)&1].hand;
  p+=data_ov002_022cf08c.replyValues[0];
  self->saved=p->index*2+p->player;
  Ov002_RequestChooseOtherHandCard(1-self->side,self->id,1);
  return 0x7e;
 case 0x7e:
  p=data_ov002_022cf08c.players[self->side&1].hand;
  p+=data_ov002_022cf08c.replyValues[0];
  self->current=p->index*2+p->player;
  Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,(u16)(((1-self->side)&1)|0x16|((self->saved&0x3ff)<<6)),
          (u16)((self->side&1)|0x16|
          ((data_ov002_022cf08c.players[self->side&1].handCount&0x3ff)<<6)),0);
  return 0x7d;
 case 0x7d:
  Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,(u16)((self->side&1)|0x16|((self->current&0x3ff)<<6)),
          (u16)(((1-self->side)&1)|0x16|
          ((data_ov002_022cf08c.players[(1-self->side)&1].handCount&0x3ff)<<6)),0);
  return 0;
 }
 return 0;
}
