#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int side; };
extern struct State data_ov002_022ce288;

extern int func_0202e234(int x);
extern void func_ov002_021d8128(int arg0, void *arg1, int arg2);
extern void func_ov002_021e1920(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e286c(int arg0);
extern void func_ov002_021e2b3c(int unused0);
extern void func_ov002_021e2c5c(int unused0);
extern int func_ov002_02257b48(void *p, void *q);
extern void func_ov002_0226b054(int arg0);
static inline int otherSide(int side, const struct Self *self) {
    return side != self->side;
}

int func_ov002_0222e9fc(void *p, void *q) {
    const int side = data_ov002_022ce288.side;
    int i;
    int id;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (!func_ov002_02257b48(p, q)) return 0;
        data_ov002_022ce288.side = data_ov002_022cf16c.turnPlayer;
        func_ov002_021e2b3c((int)&data_ov002_022ce288);
        return 0x7f;
    case 0x7f: {
        i = 0;
        if (i < data_ov002_022cf16c.players[side & 1].deckCount) {
            do {
                id = data_ov002_022cf16c.players[side & 1].deck[i].id;
                if (func_0202e234(id) != 0) {
                    func_ov002_021e1920(side, id, 0, otherSide(side, p));
                    return 0x7f;
                }
            } while (++i < data_ov002_022cf16c.players[side & 1].deckCount);
        }
        return 0x7e;
    }
    case 0x7e: {
        for (i = data_ov002_022cf16c.players[side & 1].graveCount - 1; i >= 0; i--) {
            if (func_0202e234(data_ov002_022cf16c.players[side & 1].grave[i].id)) {
                func_ov002_021d8128(side, &data_ov002_022cf16c.players[side & 1].grave[i], otherSide(side, p));
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        data_ov002_022ce288.side = 1 - side;
        if (data_ov002_022ce288.side != data_ov002_022cf16c.turnPlayer) return 0x7f;
        func_ov002_021e2c5c(data_ov002_022cf16c.turnPlayer);
        return 0x64;
    case 0x64:
        func_ov002_0226b054(1 - data_ov002_022cf16c.turnPlayer);
        return 0x63;
    case 0x63:
        func_ov002_0226b054(data_ov002_022cf16c.turnPlayer);
        return 0x62;
    case 0x62:
        func_ov002_021e286c(data_ov002_022cf16c.turnPlayer);
        return 0x61;
    case 0x61:
        func_ov002_021e286c(1 - data_ov002_022cf16c.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
