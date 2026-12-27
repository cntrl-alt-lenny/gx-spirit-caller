#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side : 1;
    u16 rest : 15;
} Card;

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Card *effect, int b);
extern int Ov002_CountMonsters(int a);
extern int Ov002_CanActivateOncePerTurn(Card *effect, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateCallOfTheMummy(Card *c, int b)
{
    u32 i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(c, b) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(c->side) != 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(c, b) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[c->side & 1].handCount) {
        do {
            if (Ov002_CountListableCards(c->side, c->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[c->side & 1].handCount);
    }
    return 0;
}
