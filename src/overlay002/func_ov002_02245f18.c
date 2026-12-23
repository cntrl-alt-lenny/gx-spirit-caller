typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:11; u16 kind:2; u16 top:2; };
struct Card { unsigned int id:13; unsigned int rest:19; };
struct State { unsigned int pad[3]; unsigned int count; char pad10[0x110]; struct Card cards[0x1d2]; };
extern struct State data_ov002_022cf16c[];
extern int func_ov002_021b9ecc(int side, int slot);
extern int func_ov002_021fbf74(int side, int owner, int slot, struct Self *self);
extern int func_ov002_021fc0c8(int side, int slot, struct Self *self);
extern int func_ov002_02245cc8(u16 *self, int value);

int func_ov002_02245f18(struct Self *self, int side, int check) {
    int restricted = 0;
    int found = 0;
    int i, j, value;
    unsigned int k;
    if (self->kind == 0 || self->kind == 3) {
        if (side == self->side) restricted = 1;
    }
    if (restricted) {
        for (i = 0; i <= 10; i++) {
            switch (func_ov002_021b9ecc(side, i)) {
            case 0x1ae9: case 0x1aea: case 0x1af9: case 0x1afa: case 0x1b04:
                found = 1;
                break;
            }
        }
        for (k = 0; k < data_ov002_022cf16c[side & 1].count; k++) {
            switch (data_ov002_022cf16c[side & 1].cards[k].id) {
            case 0x1af9: case 0x1afa: case 0x1b04: found = 1; break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 10; j++) {
            value = func_ov002_021b9ecc(i, j);
            if (value && func_ov002_021fbf74(side, i, j, self)) {
                if (!check || !restricted || found || func_ov002_02245cc8((u16 *)self, value)) return 1;
            }
        }
    }
    for (k = 0; k < data_ov002_022cf16c[side & 1].count; k++) {
        value = data_ov002_022cf16c[side & 1].cards[k].id;
        if (func_ov002_021fc0c8(side, k, self)) {
            if (!check || !restricted || found || func_ov002_02245cc8((u16 *)self, value)) return 1;
        }
    }
    return 0;
}
