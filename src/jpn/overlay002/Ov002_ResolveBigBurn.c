#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short bit:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern int Card_IsMonster(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveBigBurn(struct Self *self) {
    int current;
    int player;
    Ov002Player *list;
    int state = gOv002_Chain.state;
    player = gOv002_Duel.turnPlayer;
    { int count = gOv002_Chain.count;
    player ^= count;
    switch (state) {
    case 0x80:
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        current = gOv002_Duel.players[player & 1].graveCount - 1;
        if (current >= 0) {
        list = &gOv002_Duel.players[player & 1];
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
        gOv002_Chain.count = count + 1;
        if (count + 1 < 2) return 0x7f;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
    }
}
