#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side : 1;
    u16 rest : 15;
} Card;

struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CanActivateOncePerTurn(Card *effect, struct Ov002Effect *b);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateCallOfTheMummy(Card *c, struct Ov002Effect *b)
{
    u32 i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)c, b) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(c->side) != 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(c, b) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv002_Duel.players[c->side & 1].handCount) {
        do {
            if (Ov002_CountListableCards(c->side, c->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv002_Duel.players[c->side & 1].handCount);
    }
    return 0;
}
