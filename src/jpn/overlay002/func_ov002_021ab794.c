#include "../game/ov002_duel.h"

struct Pair { int side, slot; };
struct Event { int side, slot; int unused[2]; int id; char tail[36]; };
struct Action { int active; struct Pair from, to; };
struct State { char pad[44]; struct Event events[2]; struct Action actions[2]; };
extern struct State gOv002_Battle;

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
void func_ov002_021ab794(struct Pair *a, struct Pair *b, int c) {
 int which = gOv002_Battle.actions[0].active != 0;
 int done = 0;
 int i;
 gOv002_Battle.actions[which].active = c;
 gOv002_Battle.actions[which].from.side = a->side;
 gOv002_Battle.actions[which].from.slot = a->slot;
 if (b == 0) {
  gOv002_Battle.actions[which].to.side = 1 - a->side;
  gOv002_Battle.actions[which].to.slot = 5;
 } else {
  gOv002_Battle.actions[which].to.side = b->side;
  gOv002_Battle.actions[which].to.slot = b->slot;
 }
 for (i=0; i<2; i++) {
  if (!done && gOv002_Battle.actions[which].to.side == gOv002_Battle.events[i].side) {
   switch (gOv002_Battle.events[i].id) {
   case 0x14a4:
   case 0x1639:
   if (!((data_ov002_022cf08c.players[gOv002_Battle.events[i].side & 1].slots[gOv002_Battle.events[i].slot].flags >> 6)&1)) {
   done=1;
   if (a->side != gOv002_Battle.events[i].side) gOv002_Battle.actions[which].to.slot=a->slot;
   else gOv002_Battle.actions[which].to.slot=5;
   gOv002_Battle.actions[which].to.side ^= 1;
   }
   break;
   }
  }
 }
 if (done) return;
 if (!Ov002_SlotHasEffect(gOv002_Battle.actions[which].to.side,11,0x1930)) return;
 /* As in the original, i is 2 here, one past the last event. */
 if (a->side != gOv002_Battle.events[i].side) gOv002_Battle.actions[which].to.slot=a->slot;
 else gOv002_Battle.actions[which].to.slot=5;
 gOv002_Battle.actions[which].to.side ^= 1;
}
