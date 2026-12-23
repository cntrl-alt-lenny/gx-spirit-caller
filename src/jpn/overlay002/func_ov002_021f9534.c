#include "../game/ov002_duel.h"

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

extern struct Ce288 data_ov002_022ce1a8;

extern int func_0202b8fc(int x);
extern int func_0202e1e0(int x);
extern int func_ov002_022579d0(int a, int b);

int func_ov002_021f9534(u32 player, int kind, int idx) {
    if (player != data_ov002_022ce1a8.st->f2_0) {
        return 0;
    }
    if (kind == 11) {
        u32 id = data_ov002_022cf08c.players[player & 1].hand[idx].id;
        data_ov002_022ce1a8.st->fc = func_0202b8fc(id);
        if (func_0202e1e0(id) != 0) {
            if (data_ov002_022ce1a8.st->fc != 0xffff) {
                if (func_ov002_022579d0((int)data_ov002_022ce1a8.st, 1 - player) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}
