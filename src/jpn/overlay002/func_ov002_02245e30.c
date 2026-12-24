#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:11; u16 kind:2; u16 top:2; };

extern int Ov002_GetSlotCardId(int side, int slot);
extern int func_ov002_021fbe84(int side, int owner, int slot, struct Self *self);
extern int func_ov002_021fbfd8(int side, int slot, struct Self *self);
extern int func_ov002_02245be0(u16 *self, int value);

int func_ov002_02245e30(struct Self *self, int side, int check) {
    int restricted = 0;
    int found = 0;
    int i, j, value;
    unsigned int k;
    if (self->kind == 0 || self->kind == 3) {
        if (side == self->side) restricted = 1;
    }
    if (restricted) {
        for (i = 0; i <= 10; i++) {
            switch (Ov002_GetSlotCardId(side, i)) {
            case 0x1ae9: case 0x1aea: case 0x1af9: case 0x1afa: case 0x1b04:
                found = 1;
                break;
            }
        }
        for (k = 0; k < data_ov002_022cf08c.players[side & 1].handCount; k++) {
            switch (data_ov002_022cf08c.players[side & 1].hand[k].id) {
            case 0x1af9: case 0x1afa: case 0x1b04: found = 1; break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 10; j++) {
            value = Ov002_GetSlotCardId(i, j);
            if (value && func_ov002_021fbe84(side, i, j, self)) {
                if (!check || !restricted || found || func_ov002_02245be0((u16 *)self, value)) return 1;
            }
        }
    }
    for (k = 0; k < data_ov002_022cf08c.players[side & 1].handCount; k++) {
        value = data_ov002_022cf08c.players[side & 1].hand[k].id;
        if (func_ov002_021fbfd8(side, k, self)) {
            if (!check || !restricted || found || func_ov002_02245be0((u16 *)self, value)) return 1;
        }
    }
    return 0;
}
