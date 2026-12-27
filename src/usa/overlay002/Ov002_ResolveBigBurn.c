#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short bit:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern int Card_IsMonster(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveBigBurn(struct Self *self) {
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
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f: {
        current = data_ov002_022cf08c.players[player & 1].graveCount - 1;
        if (current >= 0) {
        list = &data_ov002_022cf08c.players[player & 1];
        do {
            if (Card_IsMonster(list->grave[current].id) != 0) {
                Ov002_QueueRemoveFromPlayByGraveCopy(player, &list->grave[current], player != self->bit);
                return 0x7f;
            }
        } while (--current >= 0);
        }
        return 0x78;
    }
    case 0x78:
        data_ov002_022ce1a8.count = count + 1;
        if (count + 1 < 2) return 0x7f;
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
    }
}
