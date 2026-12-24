#include "../game/ov002_duel.h"

struct Input {
 unsigned short card;
 unsigned short player:1;
 unsigned short row:5;
 unsigned short pad2:10;
 unsigned short pad4:6;
 unsigned short id:9;
 unsigned short pad5:1;
};

extern int Ov002_IsTargetStillThere(void *self, int flag, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_02213eac(struct Input *p) {
 int out;
 Ov002CardWord *slot = &data_ov002_022cf08c.players[p->player & 1].slots[p->row].card;
 if (p->id != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[p->player & 1].slots[p->row].active == 0) return 0;
 if (Ov002_IsTargetStillThere(p, 0, &out)) {
  int hi = (int)(unsigned short)out >> 8;
  int player = out & 0xff;
  int row = hi & 0xff;
  if (func_ov002_02257564((int)p, player, row)) {
   Ov002_QueueAddSlotEffect(player, row, (unsigned short)((unsigned char)p->player | ((unsigned char)p->row << 8)), 0x106, 0);
  }
 }
 return 0;
}
