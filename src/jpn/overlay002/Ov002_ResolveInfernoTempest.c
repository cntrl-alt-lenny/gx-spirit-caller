#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int side; };
extern struct State data_ov002_022ce1a8;

extern int Card_IsMonster(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_QueueRemoveFromPlayByDeckId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void func_ov002_0226af64(int player);
static inline int otherSide(int side, const struct Self *self) {
    return side != self->side;
}

int Ov002_ResolveInfernoTempest(void *p, void *q) {
    const int side = data_ov002_022ce1a8.side;
    int i;
    int id;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!Ov002_CanActivateEffect(p, q)) return 0;
        data_ov002_022ce1a8.side = data_ov002_022cf08c.turnPlayer;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f: {
        i = 0;
        if (i < data_ov002_022cf08c.players[side & 1].deckCount) {
            do {
                id = data_ov002_022cf08c.players[side & 1].deck[i].id;
                if (Card_IsMonster(id) != 0) {
                    Ov002_QueueRemoveFromPlayByDeckId(side, id, 0, otherSide(side, p));
                    return 0x7f;
                }
            } while (++i < data_ov002_022cf08c.players[side & 1].deckCount);
        }
        return 0x7e;
    }
    case 0x7e: {
        for (i = data_ov002_022cf08c.players[side & 1].graveCount - 1; i >= 0; i--) {
            if (Card_IsMonster(data_ov002_022cf08c.players[side & 1].grave[i].id)) {
                Ov002_QueueRemoveFromPlayByGraveCopy(side, &data_ov002_022cf08c.players[side & 1].grave[i], otherSide(side, p));
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        data_ov002_022ce1a8.side = 1 - side;
        if (data_ov002_022ce1a8.side != data_ov002_022cf08c.turnPlayer) return 0x7f;
        func_ov002_021e2b6c();
        return 0x64;
    case 0x64:
        func_ov002_0226af64(1 - data_ov002_022cf08c.turnPlayer);
        return 0x63;
    case 0x63:
        func_ov002_0226af64(data_ov002_022cf08c.turnPlayer);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(data_ov002_022cf08c.turnPlayer);
        return 0x61;
    case 0x61:
        Ov002_QueueDeckShuffle(1 - data_ov002_022cf08c.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
