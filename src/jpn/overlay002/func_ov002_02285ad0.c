struct Card { unsigned id:13; unsigned rest:19; char pad[12]; unsigned flags; };
struct Player { char pad[0x30]; struct Card cards[5]; char tail[2004]; };
struct State { char pad[0x1d0]; int own, other; char pad2[12]; int counts[5]; char pad3[8]; int slot, oppslot, clearOwn, clearOther; int f210, value; };
extern struct Player data_ov002_022cf08c[];
extern struct State data_ov002_022cd444;
extern int func_ov002_02259e8c(int x);
extern void func_ov002_0228376c(int arg);
extern int func_ov002_02284a2c(int player, int mode);
int func_ov002_02285ad0(int player) {
 int total = 0;
 int i;
 data_ov002_022cd444.own = 0;
 data_ov002_022cd444.other = 0;
 for (i=0; i<5; i++) {
  data_ov002_022cf08c[player & 1].cards[i].flags &= ~0x400000;
  data_ov002_022cf08c[player & 1].cards[i].flags &= ~0x800000;
  data_ov002_022cd444.counts[i] = 0;
 }
 if (func_ov002_02259e8c(player)) {
  func_ov002_0228376c(player);
  if (func_ov002_02284a2c(player,-1)) {
   struct Player *q = &data_ov002_022cf08c[(1-player)&1];
   do {
    data_ov002_022cf08c[player & 1].cards[data_ov002_022cd444.slot].flags |= 1 << ((data_ov002_022cf08c[player & 1].cards[data_ov002_022cd444.slot].flags >> 22 & 1) ? 23 : 22);
    if (data_ov002_022cd444.clearOwn) {
     data_ov002_022cf08c[player & 1].cards[data_ov002_022cd444.slot].id = 0;
     data_ov002_022cd444.own++;
    }
    if (data_ov002_022cd444.clearOther) {
     q->cards[data_ov002_022cd444.oppslot].id = 0;
     data_ov002_022cd444.other++;
    }
    data_ov002_022cd444.counts[data_ov002_022cd444.slot] = data_ov002_022cd444.value+1;
    total += data_ov002_022cd444.value;
    func_ov002_0228376c(player);
   } while (func_ov002_02284a2c(player,-1));
  }
 }
 return total;
}
