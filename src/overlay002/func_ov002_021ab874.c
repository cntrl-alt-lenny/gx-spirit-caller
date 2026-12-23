struct Pair { int side, slot; };
struct Event { int side, slot; int unused[2]; int id; char tail[36]; };
struct Action { int active; struct Pair from, to; };
struct State { char pad[44]; struct Event events[2]; struct Action actions[2]; };
struct Entry { char pad[16]; unsigned flags; };
struct Player { char pad[48]; struct Entry entries[5]; char tail[2004]; };
extern struct State data_ov002_022cd3f4;
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021b3ecc(int arg0, int arg1, int arg2);
void func_ov002_021ab874(struct Pair *a, struct Pair *b, int c) {
 int which = data_ov002_022cd3f4.actions[0].active != 0;
 int done = 0;
 int i;
 data_ov002_022cd3f4.actions[which].active = c;
 data_ov002_022cd3f4.actions[which].from.side = a->side;
 data_ov002_022cd3f4.actions[which].from.slot = a->slot;
 if (b == 0) {
  data_ov002_022cd3f4.actions[which].to.side = 1 - a->side;
  data_ov002_022cd3f4.actions[which].to.slot = 5;
 } else {
  data_ov002_022cd3f4.actions[which].to.side = b->side;
  data_ov002_022cd3f4.actions[which].to.slot = b->slot;
 }
 for (i=0; i<2; i++) {
  if (!done && data_ov002_022cd3f4.actions[which].to.side == data_ov002_022cd3f4.events[i].side) {
   switch (data_ov002_022cd3f4.events[i].id) {
   case 0x14a4:
   case 0x1639:
   if (!((data_ov002_022cf16c[data_ov002_022cd3f4.events[i].side & 1].entries[data_ov002_022cd3f4.events[i].slot].flags >> 6)&1)) {
   done=1;
   if (a->side != data_ov002_022cd3f4.events[i].side) data_ov002_022cd3f4.actions[which].to.slot=a->slot;
   else data_ov002_022cd3f4.actions[which].to.slot=5;
   data_ov002_022cd3f4.actions[which].to.side ^= 1;
   }
   break;
   }
  }
 }
 if (done) return;
 if (!func_ov002_021b3ecc(data_ov002_022cd3f4.actions[which].to.side,11,0x1930)) return;
 /* As in the original, i is 2 here, one past the last event. */
 if (a->side != data_ov002_022cd3f4.events[i].side) data_ov002_022cd3f4.actions[which].to.slot=a->slot;
 else data_ov002_022cd3f4.actions[which].to.slot=5;
 data_ov002_022cd3f4.actions[which].to.side ^= 1;
}
