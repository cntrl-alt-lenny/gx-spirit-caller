#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateCallOfTheMummy(Ov002Effect *c, Ov002Effect *b)
{
    u32 i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(c, b) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(c->player) != 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(c, b) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv002_Duel.players[c->player & 1].handCount) {
        do {
            if (Ov002_CountListableCards(c->player, c->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv002_Duel.players[c->player & 1].handCount);
    }
    return 0;
}
