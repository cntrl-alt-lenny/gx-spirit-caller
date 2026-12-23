#include "game/ov002_duel.h"

struct Ov002Self;
struct CardRow { char pad[0x30]; unsigned id:13; unsigned rest:19; };

extern int func_ov002_021e7868(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021c8940(int player, int slot);
extern int func_ov002_021c84e0(int player, int slot);
extern int func_0202e340(int unused0);
int func_ov002_021ec1a4(struct Ov002Self *self, int player, int idx) {
 int slot, kind; char *row;
 if (func_ov002_021e7868(self, player, idx) == 0) return 0;
 slot = idx * 0x14;
 if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0) return 0;
 kind = func_ov002_021c8940(player, idx);
 switch (*(unsigned short *)self) {
 case 0x13b0: return kind == 7;
 case 0x14cd: return kind == 3;
 case 0x14ce: return kind == 1;
 case 0x15d8: { row = (char *)&data_ov002_022cf16c.players[player & 1]; row += slot; return func_0202e340(((struct CardRow *)row)->id); }
 case 0x1ad6: return func_ov002_021c84e0(player, idx) <= 3;
 case 0x1ad7: return func_ov002_021c84e0(player, idx) <= 5;
 case 0x1b41: return kind == 7 || kind == 1;
 case 0x1b42: return kind == 15 || kind == 18;
 case 0x1b43: return kind == 3 || kind == 2;
 }
 return 1;
}
