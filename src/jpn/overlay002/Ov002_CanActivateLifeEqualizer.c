#include "../game/ov002_field.h"

int Ov002_CanActivateLifeEqualizer(void) {
    int secondLife = DUEL.players[1].lifePoints;
    int firstLife = DUEL.players[0].lifePoints;

    if (firstLife - secondLife >= 8000) {
        return 1;
    }
    return secondLife - firstLife >= 8000;
}
