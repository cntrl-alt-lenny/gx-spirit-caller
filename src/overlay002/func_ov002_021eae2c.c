#include "game/ov002_duel.h"

struct Self { u16 id; };
struct Entry { u32 :9; u32 side:1; u32 slot:4; u32 :18; };

extern char data_ov002_022ce288[];
extern struct Entry data_ov002_022ce884[];
extern int func_ov002_021c1ef0(struct Self *, int, int);
extern int func_ov002_021c8470(int a, int b);
extern int func_ov002_021c8940(int player, int slot);
int func_ov002_021eae2c(struct Self *self, int player, int idx) {
    unsigned int i;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (idx >= 5) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1ef0(self, player, idx) == 0) return 0;
    switch (self->id) {
    case 0x12cd:
        for (i = 0; i < *(u32 *)(data_ov002_022ce288 + 0x5d4); i++) {
            int type = (unsigned char)data_ov002_022ce288[0x5dc+i];
            switch (type) {
            case 6: case 7: case 8:
                if (player == data_ov002_022ce884[i].side && idx == data_ov002_022ce884[i].slot)
                    return func_ov002_021c8470(player, idx) <= 2000;
            }
        }
        break;
    case 0x184b:
        return func_ov002_021c8940(player, idx) == 7;
    }
    return 0;
}
