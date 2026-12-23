#include "game/ov002_duel.h"

struct St {
    u16 f0;
    u16 f2_0 : 1;
    u16 f2_rest : 15;
    u16 f4[4];
    u16 fc;
};

struct Ce288 {
    char pad[0x48c];
    struct St *st;
};

extern struct Ce288 data_ov002_022ce288;

extern int func_0202b950(int x);
extern int func_0202e234(int x);
extern int func_ov002_02257ab8(int a, int b);

int func_ov002_021f9624(u32 player, int kind, int idx) {
    if (player != data_ov002_022ce288.st->f2_0) {
        return 0;
    }
    if (kind == 11) {
        u32 id = data_ov002_022cf16c.players[player & 1].hand[idx].id;
        data_ov002_022ce288.st->fc = func_0202b950(id);
        if (func_0202e234(id) != 0) {
            if (data_ov002_022ce288.st->fc != 0xffff) {
                if (func_ov002_02257ab8((int)data_ov002_022ce288.st, 1 - player) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}
