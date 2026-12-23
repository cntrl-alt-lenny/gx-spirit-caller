#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short bit:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern int func_0202e1e0(int x);
extern void func_ov002_021d8038(int arg0, void *arg1, int arg2);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_0222b0e0(struct Self *self) {
    int current;
    int player;
    Ov002Player *list;
    int state = data_ov002_022ce1a8.state;
    player = data_ov002_022cf08c.turnPlayer;
    { int count = data_ov002_022ce1a8.count;
    player ^= count;
    switch (state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c(0);
        return 0x7f;
    case 0x7f: {
        current = data_ov002_022cf08c.players[player & 1].graveCount - 1;
        if (current >= 0) {
        list = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202e1e0(list->grave[current].id) != 0) {
                func_ov002_021d8038(player, &list->grave[current], player != self->bit);
                return 0x7f;
            }
        } while (--current >= 0);
        }
        return 0x78;
    }
    case 0x78:
        data_ov002_022ce1a8.count = count + 1;
        if (count + 1 < 2) return 0x7f;
        func_ov002_021e2b6c(count + 1);
        return 0;
    }
    return 0;
    }
}
