#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 rest:10;
 u16 pad4:2; u16 flag:1; u16 pad4a:3; u16 value:9; u16 pad4b:1;
} Obj;

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_QueueCommand(u16 command,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueShowTargetCopy(int player,int area,int copy);
extern void Ov002_QueueSendCardId(int player,int cardId);
extern void Ov002_QueueShowHandCard(int player,int copy);
int Ov002_ResolveInspection(Obj *self) {
 int idx;
 int id;
 Ov002CardWord *slot;
 if (self->flag) return 0;
 slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
 if (self->value != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[(1-self->side)&1].handCount != 0) {
  idx = Ov002_Random(data_ov002_022cf08c.players[(1-self->side)&1].handCount);
  id = data_ov002_022cf08c.players[(1-self->side)&1].hand[idx].id;
  Ov002_QueueCommand((u16)(((1-self->side) ? DUEL_CMD_PLAYER_BIT : 0) |
          DUEL_CMD_CYCLE_HAND_HIGHLIGHT),0,0,0);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  Ov002_QueueShowTargetCopy(1-self->side,HAND,slot[idx].index*2+slot[idx].player);
  Ov002_QueueSendCardId(1-self->side,id);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  Ov002_QueueShowHandCard(1-self->side,slot[idx].index*2+slot[idx].player);
 }
 return 0;
}
