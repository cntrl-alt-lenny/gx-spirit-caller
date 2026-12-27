#include "game/ov002_command_ids.h"

#include "ov002_core.h"

struct Ent {
    char _p0[0x6];
    u16 f6;
    u16 f8;
    char _p1[0x14 - 0xa];
};

struct Wd {
    u32 id : 13;
    u32 : 19;
    char _p[0x10];
};

void func_ov002_021d8840(unsigned player, unsigned mask) {
    int i, cnt;
    u32 seed;
    struct Wd *w;
    struct Ent *e = (struct Ent *)(data_ov002_022cf16c + (player & 1) * 0x868);

    seed = *(u32 *)(data_ov002_022d016c + 0xce4);
    cnt = 0;
    w = (struct Wd *)((char *)e + 0x30);
    for (i = 0; i < 5; i++, w++, e++) {
        if (w->id != 0 && *(u16 *)((char *)e + 0x38) == 0 && *(u16 *)((char *)e + 0x36) != 0) {
            cnt++;
        } else {
            mask &= ~(1 << i);
        }
    }
    if (cnt > 1) {
        Ov002_QueueCommand((u16)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_SHUFFLE_MONSTER_SLOTS), (u16)seed, (u16)(seed >> 16), (u16)mask);
    }
}
