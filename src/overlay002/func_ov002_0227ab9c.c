#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern void func_ov002_0227a8fc(void);
void func_ov002_0227ab9c(int a, int b) {
 Ov002Slot *r;
 data_ov002_022cd300.player = a;
 data_ov002_022cd300.slot = b;
 data_ov002_022cd300.active = 1;
 data_ov002_022cd300.mode = 0;
 r = &data_ov002_022cf16c.players[a & 1].slots[b];
 data_ov002_022cd300.count = data_ov002_022cd300.distinct = 0;
 data_ov002_022cd300.index = r->card.index * 2 + r->card.player;
 data_ov002_022cd300.card = r->card.id;
 data_ov002_022cd300.state = 2;
 data_ov002_022cd300.flags = 1;
 data_ov002_022cd300.savedCard = 0;
 func_ov002_0227a8fc();
}
