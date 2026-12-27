#include "../game/ov002_duel.h"

typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 index : 5;
    u16 unused2 : 8;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 5;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
} Card;
struct State { char pad[0x5a8]; int step; int count; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
int Ov002_ResolveThePathsOfDestiny(Card *card) {
    int side = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.step) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(side, side == card->side ? card->index : -1, 1, 1);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1] != 0)
            Ov002_QueueGainLifePoints(side, 2000);
        else
            Ov002_DealEffectDamage(card, side, 2000);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
