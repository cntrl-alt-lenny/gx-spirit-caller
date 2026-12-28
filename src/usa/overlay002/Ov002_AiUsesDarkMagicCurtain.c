#include "../game/ov002_ai.h"

extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_AiUsesDarkMagicCurtain(Ov002Effect *effect) {
    int lifePoints = DUEL.players[effect->player & 1].lifePoints;

    if (lifePoints > 4000) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
}
