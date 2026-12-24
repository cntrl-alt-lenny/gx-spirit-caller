#include "../game/ov002_duel.h"

typedef struct { u16 flags, t, v, u; char pad[0x804]; int active, state; } State;
extern State data_ov002_022ce870;
extern unsigned char data_ov002_022cd65c[];

extern void func_ov002_021b0b24(int self, int arg1);
extern void func_ov002_021b1fec(int idx, u16 id, int flag);
extern void func_ov002_021b2b08(int a, int b);
extern int Ov002_GetSlotCardId(int player, int idx);
extern void Ov002_WriteSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandChangePosition(void) {
 int f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
 int t = data_ov002_022ce870.t;
 int id;
 int v = data_ov002_022ce870.v;
 Ov002Slot *e = &data_ov002_022cf08c.players[f & 1].slots[t];
 int u = data_ov002_022ce870.u;
 if ((u16)e->card.id == 0) { data_ov002_022ce870.active = 0; return; }
 switch (data_ov002_022ce870.state) {
 case 0:
  if (u != 0 && v == 0) func_ov002_0229acd0(0x46, f, 1 - e->value, 0);
  (data_ov002_022ce870.state)++;
  break;
 case 1:
  if (Ov002_IsScreenCommandBusy(0x46) != 0) return;
  if (u != 0 && v != 0) Ov002_WriteSlotFlag(f,t,2,1);
  { int mode = v ^ e->active; int face = 1 - e->value;
    int flag = (u == 0 && v != 0) ? 1 : 0;
    func_ov002_0229acd0(0x1a,(u16)((f & 1) | ((t & 31) << 1) | ((mode & 1) << 14) | ((face & 1) << 15)),flag,0);
  }
  (data_ov002_022ce870.state)++;
  break;
 case 2:
  if (Ov002_IsScreenCommandBusy(0x1a) != 0) return;
  e->value = !e->value;
  e->active = v ^ e->active;
  if (e->active == 0 && v != 0) {
   func_ov002_021b2b08(f,t);
   if (f == *(int *)(data_ov002_022cd65c + 4)) func_ov002_021b0b24(0x1c,1);
  }
  if (e->value != 0 && Ov002_GetSlotCardId(f,t) == 0x1743) {
   int i, j;
   id = (unsigned char)f | ((unsigned char)t << 8);
   for (i=0;i<2;i++) {
    for (j=0;j<=4;j++) { func_ov002_021b1fec(data_ov002_022cf08c.players[i & 1].slots[j].chain,id,1); }
   }
  }
  if (data_ov002_022cf08c.phase == 2) data_ov002_022cf08c.players[data_ov002_022cf08c.turnPlayer & 1].slots[11].flags |= 0x100000;
  if (v != 0) {
   Ov002_WriteSlotFlag(f,t,0x13,e->active);
   data_ov002_022cf08c.players[f & 1].slots[t].flags |= 0x100;
  }
  func_ov002_0229acd0(0x24,0,0,0);
  data_ov002_022ce870.active = 0;
  break;
 }
}
