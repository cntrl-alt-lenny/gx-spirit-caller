#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern void func_ov002_0227a80c(void);
void func_ov002_0227aaac(int a, int b) {
 Ov002Slot *r;
 data_ov002_022cd220.player = a;
 data_ov002_022cd220.slot = b;
 data_ov002_022cd220.active = 1;
 data_ov002_022cd220.mode = 0;
 r = &data_ov002_022cf08c.players[a & 1].slots[b];
 data_ov002_022cd220.count = data_ov002_022cd220.distinct = 0;
 data_ov002_022cd220.index = r->card.index * 2 + r->card.player;
 data_ov002_022cd220.card = r->card.id;
 data_ov002_022cd220.state = 2;
 data_ov002_022cd220.flags = 1;
 data_ov002_022cd220.savedCard = 0;
 func_ov002_0227a80c();
}
